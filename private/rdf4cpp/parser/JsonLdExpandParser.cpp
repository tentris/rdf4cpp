#include "JsonLdExpandParser.hpp"

namespace rdf4cpp::parser::json_ld {
    /**
     * Removes what raw_json_token appends to a token: the separator of the next token and json whitespace.
     */
    static std::string_view trim_raw_token(std::string_view token) {
        static constexpr std::string_view trailing = "\n\r\t ,";
        while (!token.empty() && trailing.find(token.back()) != std::string_view::npos) {
            token.remove_suffix(1);
        }
        return token;
    }
    /**
     * The key of a field, escaped as in the document and unescaped.
     * KeyPath needs the escaped key, because simdjson finds a field by its raw key.
     * Everything else needs the unescaped key.
     */
    struct FieldKey {
        std::string_view escaped;
        std::string_view unescaped;
    };
    static FieldKey read_key(simdjson::simdjson_result<simdjson::ondemand::field> &f) {
        // escaped_key has to be read first, unescaped_key consumes the key
        std::string_view const escaped = f.escaped_key();
        std::string_view const unescaped = f.unescaped_key();
        return FieldKey{escaped, unescaped};
    }
    std::expected<ExpandedValue, ExpandParser::error_type>
    ExpandParser::value_expansion(Context const &active_conext,
                                  IRIMapping const &active_property,
                                  simdjson::ondemand::value value) {
        // https://www.w3.org/TR/json-ld11-api/#value-expansion
        TermDefinition const *active_term = active_conext.try_find_term(active_property.get_search_key());

        // 1
        if (active_term != nullptr && active_term->type_mapping.has_value() && *active_term->type_mapping == keyword_id && value.is_string()) {
            return context_parser.iri_expansion(active_conext, value.get_string(), true, false);
        }
        // 2
        if (active_term != nullptr && active_term->type_mapping.has_value() && *active_term->type_mapping == keyword_vocab && value.is_string()) {
            return context_parser.iri_expansion(active_conext, value.get_string(), true, true);
        }
        // 4
        if (active_term != nullptr && active_term->type_mapping.has_value() && *active_term->type_mapping == keyword_json) {
            return to_json_literal(value).transform([](TypedLiteralMapping &&m) -> ExpandedValue {
                return std::move(m);
            });
        }
        // the string_view overload covers the remaining steps for a string
        if (value.is_string()) {
            return value_expansion(active_conext, active_property, value.get_string());
        }
        static constexpr std::array inv_type = {keyword_id, keyword_vocab, keyword_none};
        if (active_term != nullptr && active_term->type_mapping.has_value() && !std::ranges::any_of(inv_type, [&](std::string_view a) {
                return a == *active_term->type_mapping;
            })) {
            auto t = *value.type();
            if (t != simdjson::ondemand::json_type::number && t != simdjson::ondemand::json_type::boolean) {
                return std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid type for literal")};
            }
            return stringify(value, true, std::string_view(*active_term->type_mapping) == datatypes::registry::xsd_double).transform([&](StringifyResult &&r) -> ExpandedValue {
                return TypedLiteralMapping{std::move(r.value), *active_term->type_mapping};
            });
        }
        // https://www.w3.org/TR/json-ld11-api/#object-to-rdf-conversion
        // 9
        if (value.type() == simdjson::ondemand::json_type::boolean || value.type() == simdjson::ondemand::json_type::number) {
            return stringify(value, true).transform([](StringifyResult &&r) -> ExpandedValue {
                return TypedLiteralMapping{std::move(r.value), std::string(r.datatype)};
            });
        }
        // json_type::unknown: no json value starts with this character
        return std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid json value (unknown token)")};
    }
    std::expected<ExpandedValue, ExpandParser::error_type> ExpandParser::value_expansion(Context const &active_conext,
                                                                                            IRIMapping const &active_property,
                                                                                            std::string_view value) {
        // https://www.w3.org/TR/json-ld11-api/#value-expansion
        TermDefinition const *active_term = active_conext.try_find_term(active_property.get_search_key());

        // 1
        if (active_term != nullptr && active_term->type_mapping.has_value() && *active_term->type_mapping == keyword_id) {
            return context_parser.iri_expansion(active_conext, value, true, false);
        }
        // 2
        if (active_term != nullptr && active_term->type_mapping.has_value() && *active_term->type_mapping == keyword_vocab) {
            return context_parser.iri_expansion(active_conext, value, true, true);
        }
        // 4
        static constexpr std::array inv_type = {keyword_id, keyword_vocab, keyword_none};
        if (active_term != nullptr && active_term->type_mapping.has_value() && !std::ranges::any_of(inv_type, [&](std::string_view a) {
                return a == *active_term->type_mapping;
            })) {
            return TypedLiteralMapping{std::string{value}, *active_term->type_mapping};
        }
        // 5, the condition of the step is always true for a string
        auto const &l = active_term != nullptr ? active_term->language_mapping || active_conext.language : active_conext.language;
        return StringLikeLiteralMapping{
            std::string(value),
            l.output(),
            active_term != nullptr && active_term->direction_mapping != BaseDirection::None ? active_term->direction_mapping : active_conext.base_direction,
        };
    }
    std::expected<StringifyResult, ExpandParser::error_type> ExpandParser::stringify(simdjson::ondemand::value v, bool normalize, bool force_double, bool escape_string) {
        simdjson::ondemand::json_type t{};
        if (v.type().get(t) != simdjson::SUCCESS) {
            return std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid json value")};
        }
        if (t == simdjson::ondemand::json_type::boolean) {
            bool b = false;
            if (v.get_bool().get(b) != simdjson::SUCCESS) {
                return std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid boolean (broken atom)")};
            }
            return StringifyResult{std::string{b ? "true" : "false"}, datatypes::registry::xsd_boolean};
        }
        if (t == simdjson::ondemand::json_type::number) {
            auto str = trim_raw_token(v.raw_json_token());
            if (!ContextParser::is_json_number(str)) {
                return std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid number (broken atom)")};
            }
            auto d = datatypes::registry::util::from_chars<double, "">(str);
            if (std::isinf(d)) {
                // JSON has no infinity, from_chars maps overflow to it (xsd semantics)
                return std::unexpected{make_error(ParsingError::Type::BadLiteral, "number does not fit in a double")};
            }
            if (!normalize && d == 0.0) {
                return StringifyResult{"0", datatypes::registry::xsd_integer};
            }
            if (std::floor(d) != d || std::abs(d) >= 1.0e21 || force_double) {
                if (normalize) {
                    return StringifyResult{writer::StringWriter::oneshot([&](writer::StringWriter &w) {
                                return datatypes::registry::util::to_chars_canonical(d, w);
                            }),
                            datatypes::registry::xsd_double};
                }
                return StringifyResult{std::string(str), datatypes::registry::xsd_double};
            }
            if (normalize) {
                // 2^63, the first double that int64_t cannot represent
                static constexpr double int64_limit = 9223372036854775808.0;
                if (std::abs(d) < int64_limit) {
                    return StringifyResult{writer::StringWriter::oneshot([&](writer::StringWriter &w) {
                                return datatypes::registry::util::to_chars_canonical(static_cast<int64_t>(d), w);
                            }),
                            datatypes::registry::xsd_integer};
                }
                // d is integral and below 1e21, so this is the canonical form of an integer
                return StringifyResult{std::format("{:.0f}", d), datatypes::registry::xsd_integer};
            }
            return StringifyResult{std::string(str), datatypes::registry::xsd_integer};
        }
        if (t == simdjson::ondemand::json_type::string) {
            std::string_view s;
            if (v.get_string().get(s) != simdjson::SUCCESS) {
                return std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid string")};
            }
            // the raw token keeps the escapes of the document, `get_string` checks them
            return StringifyResult{escape_string ? std::string{trim_raw_token(v.raw_json_token())} : std::string{s}, datatypes::registry::xsd_string};
        }
        bool null = false;
        if (v.is_null().get(null) != simdjson::SUCCESS) {
            return std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid null (broken atom)")};
        }
        if (null) {
            return StringifyResult{std::string{"null"}, ""};
        }
        const auto from_raw = [&](auto v2) -> std::expected<StringifyResult, error_type> {
            std::string_view raw;
            auto val = ContextParser::json_validation_result_to_error(context_parser.validate_json(v2));
            if (val.has_value()) {
                return std::unexpected(*val);
            }
            v2.reset();
            if (v2.raw_json().get(raw) != simdjson::SUCCESS) {
                return std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid json value")};
            }
            return StringifyResult{std::string{trim_raw_token(raw)}, ""};
        };
        if (t == simdjson::ondemand::json_type::object) {
            simdjson::ondemand::object obj;
            if (auto const ec = v.get_object().get(obj); ec != simdjson::SUCCESS) {
                return std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid json value")};
            }
            return from_raw(obj);
        }
        if (t == simdjson::ondemand::json_type::array) {
            simdjson::ondemand::array arr;
            if (auto const ec = v.get_array().get(arr); ec != simdjson::SUCCESS) {
                return std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid json value")};
            }
            return from_raw(arr);
        }
        return std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid json value")};
    }
    std::expected<TypedLiteralMapping, ExpandParser::error_type> ExpandParser::to_json_literal(simdjson::ondemand::value v) {
        return stringify(v, false, false, true).transform([](StringifyResult &&r) {
            return TypedLiteralMapping{std::move(r.value), std::string{rdf_json_datatype}};
        });
    }
    std::expected<ExpandedLevel, ExpandParser::error_type> ExpandParser::expand_level(params::ExpandParams p) {
        std::expected<ExpandedLevel, error_type> result{};
        if (!context_parser.stack_limiter.check()) {
            result = std::unexpected(make_error(ParsingError::Type::LimitExceeded, "stack limit"));
            return result;
        }

        if (p.is_json_literal) {
            result = to_json_literal(p.element).transform([](TypedLiteralMapping &&m) -> ExpandedLevel {
                return std::move(m);
            });
            return result;
        }

        // https://www.w3.org/TR/json-ld11-api/#expansion-algorithm
        // 1
        if (!p.assume_no_scalar && !p.element_obj.has_value()) {
            auto null = p.element.is_null();
            if (!null.has_value()) {
                result = std::unexpected(make_error(ParsingError::Type::BadSyntax, "invalid expand (broken null)"));
                return result;
            }
            if (*null) {
                result = Null{};
                return result;
            }
        }
        // 2
        // frame_expansion is unused
        // 3
        TermDefinition const *active_term = p.active_context.try_find_term(p.active_property.get_search_key());
        auto property_scoped_context = active_term != nullptr && active_term->context.has_value() ? &*active_term->context : nullptr;
        auto *active_ctx = &p.active_context;
        auto *active_ctx_for_local = &p.active_context;
        // 4
        if (!p.element_obj.has_value() && p.element.is_scalar()) {
            if (p.active_property.type == IRIMappingType::None || p.active_property.is_keyword(keyword_graph)) {
                // the parser drops the scalar, so simdjson on-demand never checks it
                if (auto err = ContextParser::json_validation_result_to_error(context_parser.validate_json(p.element), ParsingError::Type::BadSyntax, "free floating scalar (broken json):"); err.has_value()) {
                    result = std::unexpected(std::move(*err));
                    return result;
                }
                result = Null{};
                return result;
            }
            std::optional<Context> ctx = std::nullopt;
            if (property_scoped_context != nullptr) {
                size_t number_of_remote_contexts = 0;
                auto r = context_parser.parse_local_context(simdjson::padded_string_view{property_scoped_context->context}, {
                    .active_context = p.active_context,
                    .base_iri = active_term->base_iri.has_value() ? *active_term->base_iri : p.base_iri,
                    .base_url = property_scoped_context->base_url,
                    .remote_contexts = {},
                    .number_of_remote_contexts = number_of_remote_contexts,
                });
                if (!r.has_value()) {
                    result = std::unexpected(r.error());
                    return result;
                }
                ctx = std::move(*r);
                active_ctx = &*ctx;
            }
            // no need to keep the context alive
            auto v = value_expansion(*active_ctx, p.active_property, p.element);
            if (v.has_value()) {
                result = std::visit([&]<typename T>(T &&t) -> std::expected<ExpandedLevel, error_type> {
                    if constexpr (std::same_as<T, IRIMapping>) {
                        ExpandedMap m{};
                        auto &e = m.entries.emplace_back(IRIMapping{std::string{keyword_id}, IRIMappingType::Keyword});
                        e.keyword_values.emplace_back(std::forward<T>(t));
                        m.expanded_from_no_map = true;
                        return ExpandedLevel{std::move(m)};
                    } else {
                        return ExpandedLevel{std::forward<T>(t)};
                    }
                },
                                  std::move(*v));
                return result;
            }
            result = std::unexpected{std::move(v.error())};
            return result;
        }
        // 5
        if (p.element.type() == simdjson::ondemand::json_type::array) {
            // check for array happens before any call to expand
            result = std::unexpected(make_error(ParsingError::Type::BadSyntax, "unexpected array in expand?"));
            return result;
        }
        // 6
        auto elem_object = p.element_obj.has_value() ? *p.element_obj : static_cast<simdjson::ondemand::object>(p.element);
        // 7
        if (active_ctx->previous_context != nullptr && !p.from_map) {
            bool clear = true;
            bool has_id = false;
            bool any_other = false;
            for (auto e : elem_object) {
                auto x = context_parser.iri_expansion(*active_ctx, e.unescaped_key(), false, true);
                if (x.has_value() && x->is_keyword(keyword_value)) {
                    clear = false;
                    break;
                }
                if (x.has_value() && x->is_keyword(keyword_id)) {
                    has_id = true;
                } else {
                    any_other = true;
                }
            }
            elem_object.reset();
            if (has_id && !any_other) {
                clear = false;
            }
            if (clear) {
                active_ctx = active_ctx->previous_context;
            }
        }
        // 8
        auto &result_map = std::get<ExpandedMap>(*result);
        if (property_scoped_context != nullptr) {
            size_t number_of_remote_contexts = 0;
            auto r = context_parser.parse_local_context(simdjson::padded_string_view{property_scoped_context->context}, {
                .active_context = *active_ctx_for_local,
                .base_iri = active_term->base_iri.has_value() ? *active_term->base_iri : p.base_iri,
                .base_url = property_scoped_context->base_url,
                .remote_contexts = {},
                .override_protected = true,
                .number_of_remote_contexts = number_of_remote_contexts,
            });
            if (!r.has_value()) {
                result = std::unexpected(r.error());
                return result;
            }
            result_map.active_context = &result_map.context_storage.emplace_front(std::move(*r));
            active_ctx = result_map.active_context;
        }
        // 9
        {
            auto [c, v] = try_get_field<simdjson::ondemand::value>(elem_object, keyword_context);
            if (c != simdjson::NO_SUCH_FIELD) {
                if (c != simdjson::SUCCESS) {
                    result = std::unexpected(make_error(ParsingError::Type::BadSyntax, "invalid context"));
                    return result;
                }
                size_t number_of_remote_contexts = 0;
                auto r = context_parser.parse_context(v, {
                    .active_context = *active_ctx,
                    .base_iri = p.base_iri,
                    .base_url = context_parser.original_base_iri,
                    .remote_contexts = {},
                    .number_of_remote_contexts = number_of_remote_contexts,
                });
                if (!r.has_value()) {
                    result = std::unexpected(r.error());
                    return result;
                }
                result_map.active_context = &result_map.context_storage.emplace_front(std::move(*r));
                active_ctx = result_map.active_context;
            }
        }
        // 10
        auto *type_scoped_ctx = active_ctx;
        // 11
        std::optional<std::string> input_type = std::nullopt;
        {
            // unescaped key (for ordering) and escaped key (for looking up the field)
            std::vector<std::pair<std::string, std::string>> types{};
            elem_object.reset();
            for (auto kv : elem_object) {
                auto [k_escaped, k] = read_key(kv);
                auto ex = context_parser.iri_expansion(*active_ctx, k, false, true);
                if (ex.has_value() && ex->type == IRIMappingType::Keyword && ex->data == keyword_type) {
                    types.emplace_back(k, k_escaped);
                }
            }
            std::ranges::sort(types);
            elem_object.reset();

            auto handle_type = [&](std::string_view v) -> std::optional<error_type> {
                if (!input_type.has_value()) {
                    auto ex = context_parser.iri_expansion(*active_ctx, v, false, true);
                    if (ex.has_value() && ex->type != IRIMappingType::None) {
                        input_type = std::move(ex->data);
                    }
                }
                auto *term = type_scoped_ctx->try_find_term(v);
                if (term == nullptr || !term->context.has_value()) {
                    return std::nullopt;
                }
                size_t number_of_remote_contexts = 0;
                auto r = context_parser.parse_local_context(simdjson::padded_string_view{term->context->context}, {
                    .active_context = *active_ctx,
                    .base_iri = p.base_iri,
                    .base_url = term->context->base_url,
                    .remote_contexts = {},
                    .override_protected = false,
                    .propagate = false,
                    .number_of_remote_contexts = number_of_remote_contexts,
                });
                if (!r.has_value()) {
                    return r.error();
                }
                result_map.active_context = &result_map.context_storage.emplace_front(std::move(*r));
                active_ctx = result_map.active_context;
                return std::nullopt;
            };
            for (auto const &[k, k_escaped] : types) {
                auto [c, v] = try_get_field<simdjson::ondemand::value>(elem_object, std::string_view{k_escaped});
                if (c == simdjson::SUCCESS) {
                    if (v.is_string()) {
                        auto e = handle_type(v.get_string());
                        if (e.has_value()) {
                            result = std::unexpected(*e);
                            return result;
                        }
                    } else {
                        simdjson::ondemand::array a;
                        if (v.get(a) == simdjson::SUCCESS) {
                            std::vector<std::string> t{};
                            for (auto e : a) {
                                if (e.is_string()) {
                                    t.emplace_back(e);
                                }
                            }
                            std::ranges::sort(t);
                            for (auto const &e : t) {
                                auto err = handle_type(e);
                                if (err.has_value()) {
                                    result = std::unexpected(*err);
                                    return result;
                                }
                            }
                        }
                    }
                }
            }
        }
        // 12 + 13 + 14
        {
            elem_object.reset();
            auto r = expand_level_nested_recursive({
                .result = result_map,
                .elem_obj = elem_object,
                .active_ctx = *active_ctx,
                .type_scoped_context = *type_scoped_ctx,
                .active_path = {},
                .active_property = p.active_property,
                .input_type = input_type,
                .base_iri = p.base_iri,
            });
            if (r.has_value()) {
                result = std::unexpected(*r);
                return result;
            }
        }

        // 15
        elem_object.reset();
        {
            auto *val = result_map.try_find_keyword(keyword_value);
            if (val != nullptr) {
                for (auto const &e : result_map.entries) {
                    static constexpr std::array kw = {keyword_direction, keyword_index, keyword_language, keyword_type, keyword_value};
                    if (e.key.type != IRIMappingType::Keyword
                        || !std::ranges::any_of(kw, [&](std::string_view a) {
                               return a == e.key.data;
                           })) {
                        result = std::unexpected(make_error(ParsingError::Type::BadSyntax, "invalid value object (invalid keyword)"));
                        return result;
                    }
                }
                auto *type = result_map.try_find_keyword(keyword_type);
                auto *lang = result_map.try_find_keyword(keyword_language);
                auto *dir = result_map.try_find_keyword(keyword_direction);
                if (type != nullptr && (lang != nullptr || dir != nullptr)) {
                    result = std::unexpected(make_error(ParsingError::Type::BadSyntax, "invalid value object (type and language or direction)"));
                    return result;
                }
                auto [c, val_obj] = try_get_field<simdjson::ondemand::value>(elem_object, val->path);
                if (c != simdjson::SUCCESS) {
                    result = std::unexpected(make_error(ParsingError::Type::BadSyntax, "invalid value object (val not found)"));
                    return result;
                }
                if (type != nullptr && (type->is_json_literal || type->has_keyword_value(keyword_json))) {
                    result = to_json_literal(val_obj).transform([](TypedLiteralMapping &&m) -> ExpandedLevel {
                        return std::move(m);
                    });
                    return result;
                }
                auto val_obj_null = val_obj.is_null();
                if (!val_obj_null.has_value()) {
                    result = std::unexpected(make_error(ParsingError::Type::BadSyntax, "invalid value object (broken atom)"));
                    return result;
                }
                if (*val_obj_null) {
                    result = Null{};
                    return result;
                }
                if (lang != nullptr || dir != nullptr) {
                    if (val_obj.is_string()) {
                        std::optional<std::string> lang_obj = std::nullopt;
                        if (lang != nullptr) {
                            auto [ec, l] = try_get_field<std::string_view>(elem_object, lang->path);
                            if (ec != simdjson::SUCCESS) {
                                result = std::unexpected(make_error(ParsingError::Type::BadSyntax, "invalid language-tagged value"));
                                return result;
                            }
                            lang_obj = std::string(l);
                        }
                        BaseDirection d = BaseDirection::None;
                        if (dir != nullptr && dir->keyword_values.size() == 1) {
                            auto &s = dir->keyword_values[0].data;  // NOLINT(*-pro-bounds-avoid-unchecked-container-access)
                            auto bd = try_parse_base_direction(s);
                            if (bd.has_value()) {
                                d = *bd;
                            }
                        }
                        result = StringLikeLiteralMapping{
                            std::string{std::string_view{val_obj.get_string()}},
                            std::move(lang_obj),
                            d,
                        };
                        return result;
                    }
                    result = std::unexpected(make_error(ParsingError::Type::BadSyntax, "invalid language-tagged value"));
                    return result;
                }
                bool fd = false;
                if (type != nullptr) {
                    if (type->keyword_values.size() != 1 || type->keyword_values[0].type != IRIMappingType::IRI) {  // NOLINT(*-pro-bounds-avoid-unchecked-container-access)
                        result = std::unexpected(make_error(ParsingError::Type::BadSyntax, "invalid typed value"));
                        return result;
                    }
                    if (type->keyword_values[0].data == std::string_view(datatypes::registry::xsd_double)) {  // NOLINT(*-pro-bounds-avoid-unchecked-container-access)
                        fd = true;
                    }
                }
                auto str = stringify(val_obj, true, fd, false);
                if (!str.has_value()) {
                    result = std::unexpected{std::move(str.error())};
                    return result;
                }
                auto &[s, t] = *str;
                if (type != nullptr) {
                    result = TypedLiteralMapping{
                        std::move(s),
                        std::move(type->keyword_values[0].data),  // NOLINT(*-pro-bounds-avoid-unchecked-container-access)
                    };
                    return result;
                }
                if (!t.empty()) {
                    result = TypedLiteralMapping{
                        std::move(s),
                        std::string(t),
                    };
                    return result;
                }
                result = StringLikeLiteralMapping{
                    std::move(s),
                    std::nullopt,
                    BaseDirection::None,
                };
                return result;
            }
        }
        // 17
        {
            if (result_map.try_find_keyword(keyword_set) != nullptr || result_map.try_find_keyword(keyword_list) != nullptr) {
                size_t expected_size = 1;
                if (result_map.try_find_keyword(keyword_index) != nullptr) {
                    expected_size = 2;
                }
                if (result_map.entries.size() != expected_size) {
                    result = std::unexpected(make_error(ParsingError::Type::BadSyntax, "invalid set or list object"));
                    return result;
                }
                auto *set = result_map.try_find_keyword(keyword_set);
                if (set != nullptr) {
                    auto [c, el] = try_get_field<simdjson::ondemand::value>(elem_object, set->path);
                    if (c != simdjson::SUCCESS) {
                        result = std::unexpected(make_error(ParsingError::Type::BadSyntax, "set path not found?"));
                        return result;
                    }
                    auto* active_ctx_storage = result_map.active_context;
                    auto ctx_storage = std::move(result_map.context_storage);
                    if (el.type() == simdjson::ondemand::json_type::array) {
                        result = ExpandedArray{};
                        auto& a = std::get<ExpandedArray>(*result);
                        a.array = static_cast<simdjson::ondemand::array>(el);
                        a.context_storage = std::move(ctx_storage);
                        a.active_context = active_ctx_storage;
                        return result;
                    }
                    auto inner = expand_level({
                        .active_context = *active_ctx,
                        .active_property = p.active_property,
                        .element = el,
                        .base_iri = p.base_iri,
                        .from_map = false,
                    });
                    // the paths of the inner entries are relative to the @set value, but parse looks them up
                    // in the element containing @set, so they need the path to the @set value as prefix.
                    // the paths inside next_level_pre_expanded are relative to the value their entry points to and stay as they are.
                    if (inner.has_value() && std::holds_alternative<ExpandedMap>(*inner)) {
                        // expanding the @set value moved the iterator into it. parse converts the element containing @set
                        // to an object again, which requires the iterator to be at the start of that object.
                        elem_object.reset();
                        auto& map = std::get<ExpandedMap>(*inner);
                        for (auto &entry : map.entries) {
                            if (!entry.path.keys.empty()) {
                                entry.path.keys.insert(entry.path.keys.begin(), set->path.keys.begin(), set->path.keys.end());
                            }
                        }
                        map.splice_contexts(ctx_storage);
                        if (map.active_context == nullptr) {
                            map.active_context = active_ctx_storage;
                        }
                    }
                    if (inner.has_value() && std::holds_alternative<simdjson::ondemand::array>(*inner)) {
                        result = ExpandedArray{};
                        auto& a = std::get<ExpandedArray>(*result);
                        a.array = std::get<simdjson::ondemand::array>(*inner);
                        a.context_storage = std::move(ctx_storage);
                        a.active_context = active_ctx_storage;
                        return result;
                    }
                    if (inner.has_value() && std::holds_alternative<ExpandedArray>(*inner)) {
                        auto& ea = std::get<ExpandedArray>(*inner);
                        ea.splice_contexts(ctx_storage);
                    }
                    result = std::move(inner);
                    return result;
                }
            }
        }
        // 18
        if (result_map.try_find_keyword(keyword_language) != nullptr && result_map.entries.size() == 1) {
            result = Null{};
            return result;
        }
        // 19
        if (p.active_property.type == IRIMappingType::None || p.active_property.is_keyword(keyword_graph)) {
            if (result_map.entries.empty()) {
                result = Null{};
                return result;
            }
            if (result_map.entries.size() == 1 && (result_map.try_find_keyword(keyword_value) != nullptr || result_map.try_find_keyword(keyword_list) != nullptr || result_map.try_find_keyword(keyword_id) != nullptr)) {
                result = Null{};
                return result;
            }
        }
        // 20
        if (result_map.entries.empty()) {
            result_map.expanded_from_no_map = true;
        }
        return result;
    }
    std::optional<ExpandParser::error_type> ExpandParser::expand_level_nested_recursive(params::ExpandNestedParams p) {
        std::optional<ExpandParser::error_type> res = std::nullopt;

        if (!context_parser.stack_limiter.check()) {
            res = make_error(ParsingError::Type::LimitExceeded, "stack limit");
            return res;
        }

        for (auto kv : p.elem_obj) {
            // 13.1
            auto [k_escaped, k] = read_key(kv);
            simdjson::ondemand::value v = *kv.value();
            if (k == keyword_context) {
                continue;
            }
            // 13.2
            auto expanded_property = context_parser.iri_expansion(p.active_ctx, k, false, true);
            if (!expanded_property.has_value()) {
                res = expanded_property.error();
                return res;
            }
            // 13.3
            if (expanded_property->type == IRIMappingType::None
                || !(expanded_property->type == IRIMappingType::Keyword
                     || expanded_property->data.find(':') != std::string::npos)) {
                res = ContextParser::json_validation_result_to_error(context_parser.validate_json(v));
                if (res.has_value()) {
                    return res;
                }
                continue;
            }
            // 13.4
            if (expanded_property->type == IRIMappingType::Keyword) {
                // 13.4.1
                if (p.active_property.is_keyword(keyword_reverse)) {
                    res = make_error(ParsingError::Type::BadSyntax, "invalid reverse property map (expanding map)");
                    return res;
                }
                // 13.4.2
                auto existing_entry = p.result.try_find_entry(*expanded_property);
                {
                    if (existing_entry != nullptr && expanded_property->data != keyword_type && expanded_property->data != keyword_included) {
                        res = make_error(ParsingError::Type::BadSyntax, "colliding keywords");
                        return res;
                    }
                }
                // 13.4.3
                ExpandedMapEntry expanded_value{};
                expanded_value.is_reverse = p.reverse;
                if (expanded_property->data == keyword_id) {
                    if (!v.is_string()) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid @id value");
                        return res;
                    }
                    auto r = context_parser.iri_expansion(p.active_ctx, static_cast<std::string_view>(v), true, false);
                    if (!r.has_value()) {
                        res =  r.error();
                        return res;
                    }
                    expanded_value.keyword_values.emplace_back(std::move(*r));
                }
                // 13.4.4
                else if (expanded_property->data == keyword_type) {
                    auto &ent = existing_entry == nullptr ? expanded_value : *existing_entry;
                    if (v.is_string()) {
                        auto r = context_parser.iri_expansion(p.type_scoped_context, static_cast<std::string_view>(v), true, true);
                        if (!r.has_value()) {
                            res =  r.error();
                            return res;
                        }
                        ent.keyword_values.emplace_back(std::move(*r));
                    } else if (v.type() == simdjson::ondemand::json_type::array) {
                        for (auto e : static_cast<simdjson::ondemand::array>(v)) {
                            auto r = context_parser.iri_expansion(p.type_scoped_context, e, true, true);
                            if (!r.has_value()) {
                                res =  r.error();
                                return res;
                            }
                            ent.keyword_values.emplace_back(std::move(*r));
                        }
                    } else {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid type value");
                        return res;
                    }
                }
                // 13.4.5
                else if (expanded_property->data == keyword_graph) {
                    expanded_value.path = p.active_path;
                    expanded_value.path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);
                }
                // 13.4.6
                else if (expanded_property->data == keyword_included) { // NOLINT(*-branch-clone)
                    expanded_value.path = p.active_path;
                    expanded_value.path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);
                }
                // 13.4.7
                else if (expanded_property->data == keyword_value) {
                    if (p.value_is_error) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid @nest value (contains @value)");
                        return res;
                    }
                    if (p.input_type == keyword_json || v.is_scalar()) {
                        expanded_value.path = p.active_path;
                        expanded_value.path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);
                        expanded_value.is_json_literal = p.input_type == keyword_json;
                    } else {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid value object value");
                        return res;
                    }
                }
                // 13.4.8
                else if (expanded_property->data == keyword_language) {
                    if (!v.is_string()) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid language-tagged string");
                        return res;
                    }
                    expanded_value.path = p.active_path;
                    expanded_value.path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);
                }
                // 13.4.9
                else if (expanded_property->data == keyword_direction) {
                    if (!v.is_string()) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid language-tagged string");
                        return res;
                    }
                    auto s = static_cast<std::string_view>(v);
                    if (s != "ltr" && s != "rtl") {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid language-tagged string");
                        return res;
                    }
                    expanded_value.keyword_values.emplace_back(std::string{s}, IRIMappingType::None);
                }
                // 13.4.10
                else if (expanded_property->data == keyword_index) {
                    if (!v.is_string()) {
                        res = make_error(ParsingError::Type::BadSyntax, " invalid @index value");
                        return res;
                    }
                    expanded_value.path = p.active_path;
                    expanded_value.path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);
                }
                // 13.4.11
                else if (expanded_property->data == keyword_list) {
                    if (p.active_property.type == IRIMappingType::None || p.active_property.is_keyword(keyword_graph)) {
                        res = ContextParser::json_validation_result_to_error(context_parser.validate_json(v));
                        if (res.has_value()) {
                            return res;
                        }
                        continue;
                    }
                    expanded_value.path = p.active_path;
                    expanded_value.path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);
                }
                // 13.4.12
                else if (expanded_property->data == keyword_set) {
                    expanded_value.path = p.active_path;
                    expanded_value.path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);
                }
                // 13.4.13
                else if (expanded_property->data == keyword_reverse) {
                    simdjson::ondemand::object v_obj;
                    if (v.get(v_obj) != simdjson::SUCCESS) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid @reverse value (not a object)");
                        return res;
                    }
                    KeyPath path = p.active_path;
                    path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);
                    res = expand_level_nested_recursive({
                        .result = p.result,
                        .elem_obj = v_obj,
                        .active_ctx = p.active_ctx,
                        .type_scoped_context = p.type_scoped_context,
                        .active_path = path,
                        .active_property = p.active_property,
                        .input_type = p.input_type,
                        .base_iri = p.base_iri,
                        .reverse = !p.reverse,
                        .value_is_error = true,
                    });
                    if (res.has_value()) {
                        return res;
                    }
                    res = std::nullopt;
                }
                // 13.4.14 + 14
                else if (expanded_property->data == keyword_nest) {
                    for (ValueArrayIter iter{v}; iter != iter.end(); ++iter) {
                        simdjson::ondemand::object iter_obj;
                        if (iter->get(iter_obj) != simdjson::SUCCESS) {
                            res = make_error(ParsingError::Type::BadSyntax, "invalid @nest value (not a object)");
                            return res;
                        }
                        KeyPath path = p.active_path;
                        path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);
                        iter.push_index(path);
                        res = expand_level_nested_recursive({
                            .result = p.result,
                            .elem_obj = iter_obj,
                            .active_ctx = p.active_ctx,
                            .type_scoped_context = p.type_scoped_context,
                            .active_path = path,
                            .active_property = p.active_property,
                            .input_type = p.input_type,
                            .base_iri = p.base_iri,
                            .reverse = p.reverse,
                            .value_is_error = true,
                        });
                        if (res.has_value()) {
                            return res;
                        }
                        res = std::nullopt;
                    }
                }
                else {
                    res = ContextParser::json_validation_result_to_error(context_parser.validate_json(v));
                    if (res.has_value()) {
                        return res;
                    }
                }
                // 13.4.16
                if (!expanded_value.path.keys.empty() || !expanded_value.keyword_values.empty()) {
                    expanded_value.key = std::move(*expanded_property);
                    p.result.entries.emplace_back(std::move(expanded_value));
                }
                continue;
            }
            // 13.5
            auto *term_definition = p.active_ctx.try_find_term(expanded_property->get_search_key());
            // 13.6
            ExpandedMapEntry expanded_value{};
            expanded_value.is_reverse = p.reverse;
            if (term_definition != nullptr && term_definition->type_mapping == keyword_json) {
                expanded_value.path = p.active_path;
                expanded_value.path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);
                expanded_value.is_json_literal = true;
            }
            // 13.7
            else if (term_definition != nullptr && term_definition->has_container_mapping(ContainerMapping::Language) && v.type() == simdjson::ondemand::json_type::object) {
                expanded_value.path = p.active_path;
                expanded_value.path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);
                expanded_value.language_map = p.active_ctx.base_direction;
                if (term_definition != nullptr && term_definition->direction_mapping != BaseDirection::None) {
                    expanded_value.language_map = term_definition->direction_mapping;
                }
            }
            // 13.8
            else if (term_definition != nullptr && (term_definition->has_container_mapping(ContainerMapping::Index) || term_definition->has_container_mapping(ContainerMapping::Type) || term_definition->has_container_mapping(ContainerMapping::Id))
                     && v.type() == simdjson::ondemand::json_type::object) {

                // 13.8.2
                IRIMapping index_key{std::string{keyword_index}, IRIMappingType::Keyword};
                {
                    auto *t = p.active_ctx.try_find_term(k);
                    if (t != nullptr && t->index_mapping.type != IRIMappingType::None) {
                        index_key = t->index_mapping;
                    }
                }

                // 13.8.3
                for (auto kw : simdjson::ondemand::object{v}) {
                    auto [index_escaped, index] = read_key(kw);
                    auto w = *kw.value();

                    Context const *map_context = nullptr;
                    // 13.8.3.1
                    if (term_definition->has_container_mapping(ContainerMapping::Id) || term_definition->has_container_mapping(ContainerMapping::Type)) {
                        map_context = p.active_ctx.previous_context;
                    }
                    // 13.8.3.1&3
                    if (map_context == nullptr) {
                        map_context = &p.active_ctx;
                    }

                    // 13.8.3.2
                    if (term_definition->has_container_mapping(ContainerMapping::Type)) {
                        auto *index_term = map_context->try_find_term(index);
                        if (index_term != nullptr && index_term->context.has_value()) {
                            size_t number_of_remote_contexts = 0;
                            auto r = context_parser.parse_local_context(simdjson::padded_string_view{index_term->context->context}, {
                                .active_context = *map_context,
                                .base_iri = index_term->base_iri.value_or(""),
                                .base_url = index_term->context->base_url,
                                .remote_contexts = {},
                                .number_of_remote_contexts = number_of_remote_contexts,
                            });
                            if (!r.has_value()) {
                                res = r.error();
                                return res;
                            }
                            map_context = &p.result.context_storage.emplace_front(std::move(*r));
                        }
                    }

                    // 13.8.3.4
                    auto expanded_index = context_parser.iri_expansion(p.active_ctx, index, false, true);
                    if (!expanded_index.has_value()) {
                        res = expanded_index.error();
                        return res;
                    }

                    // 13.8.3.7
                    for (ValueArrayIter iter{w}; iter != iter.end(); ++iter) {
                        auto index_value = *iter;
                        auto ex = expanded_value;
                        ex.active_context = map_context;
                        ExpandedMap *next_lvl = nullptr;
                        std::optional<simdjson::ondemand::object> index_value_obj = std::nullopt;
                        // 13.8.3.7.1
                        if (term_definition->has_container_mapping(ContainerMapping::Graph) && !is_graph_object(index_value, p.active_ctx, index_value_obj)) {
                            ex.next_level_pre_expanded = ExpandedMap{};
                            next_lvl = &std::get<ExpandedMap>(*ex.next_level_pre_expanded);
                            auto &ge = next_lvl->entries.emplace_back(IRIMapping{std::string{keyword_graph}, IRIMappingType::Keyword});

                            ex.path = p.active_path;
                            ex.path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);

                            ge.path.keys.emplace_back(std::in_place_type<std::string>, index_escaped);
                            iter.push_index(ge.path);
                        } else {
                            auto nl = expand_level({
                                .active_context = *map_context,
                                .active_property = *expanded_property,
                                .element = index_value,
                                .base_iri = p.base_iri,
                                .from_map = true,
                                .element_obj = index_value_obj,
                            });
                            if (!nl.has_value()) {
                                res = nl.error();
                                return res;
                            }
                            ex.next_level_pre_expanded = std::move(*nl);
                            if (std::holds_alternative<ExpandedMap>(*ex.next_level_pre_expanded)) {
                                next_lvl = &std::get<ExpandedMap>(*ex.next_level_pre_expanded);
                            }

                            ex.path = p.active_path;
                            ex.path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);
                            ex.path.keys.emplace_back(std::in_place_type<std::string>, index_escaped);
                            iter.push_index(ex.path);
                        }
                        auto has_keyword = [&](std::string_view kwo) {
                            return next_lvl != nullptr && next_lvl->try_find_keyword(kwo) != nullptr;
                        };
                        // 13.8.3.7.2
                        if (term_definition->has_container_mapping(ContainerMapping::Index) && !index_key.is_keyword(keyword_index) && !expanded_index->is_keyword(keyword_none)) {
                            auto reexpanded_index = value_expansion(p.active_ctx, index_key, index);
                            if (!reexpanded_index.has_value()) {
                                res = reexpanded_index.error();
                                return res;
                            }
                            auto expanded_index_key = context_parser.iri_expansion(p.active_ctx, index_key.data, false, true);
                            if (!expanded_index_key.has_value()) {
                                res = expanded_index_key.error();
                                return res;
                            }
                            if (next_lvl == nullptr) {
                                res = make_error(ParsingError::Type::BadSyntax, "invalid value object (attempting to add invalid index)");
                                return res;
                            }
                            auto &e = next_lvl->entries.emplace_back(std::move(*expanded_index_key));
                            e.pre_expanded_value = std::move(*reexpanded_index);
                        }
                        // 13.8.3.7.3
                        else if (term_definition->has_container_mapping(ContainerMapping::Index) && !has_keyword(keyword_index)
                                 && !expanded_index->is_keyword(keyword_none)) {
                            // skipped, @index is ignored
                        }
                        // 13.8.3.7.4
                        else if (term_definition->has_container_mapping(ContainerMapping::Id) && !has_keyword(keyword_id)
                                 && !expanded_index->is_keyword(keyword_none)) {
                            auto id = context_parser.iri_expansion(p.active_ctx, index, true, false);
                            if (!id.has_value()) {
                                res = id.error();
                                return res;
                            }
                            if (next_lvl == nullptr) {
                                res =  make_error(ParsingError::Type::BadSyntax, "invalid value object (attempting to add invalid id)");
                                return res;
                            }
                            auto &e = next_lvl->entries.emplace_back(IRIMapping{std::string{keyword_id}, IRIMappingType::Keyword});
                            e.keyword_values.emplace_back(std::move(*id));
                        }
                        // 13.8.3.7.5
                        else if (term_definition->has_container_mapping(ContainerMapping::Type) && !expanded_index->is_keyword(keyword_none)) {
                            if (next_lvl == nullptr) {
                                res = make_error(ParsingError::Type::BadSyntax, "invalid value object (attempting to add invalid type)");
                                return res;
                            }
                            auto &e = next_lvl->entries.emplace_back(IRIMapping{std::string{keyword_type}, IRIMappingType::Keyword});
                            e.keyword_values.emplace_back(*expanded_index);
                        }
                        // 13.13
                        if (term_definition != nullptr && term_definition->is_reverse_property) {
                            ex.is_reverse = !p.reverse;
                        }
                        if (!ex.path.keys.empty() || !ex.keyword_values.empty()) {
                            ex.key = *expanded_property;
                            p.result.entries.emplace_back(std::move(ex));
                        }
                    }
                }
                continue;
            }
            // 13.10
            else if (v.type() == simdjson::ondemand::json_type::null) {
                if (!v.is_null().has_value()) {
                    res = make_error(ParsingError::Type::BadSyntax, "failed to expand (broken null)");
                    return res;
                }
                continue;
            }
            // 13.9
            else {
                expanded_value.path = p.active_path;
                expanded_value.path.keys.emplace_back(std::in_place_type<std::string>, k_escaped);
            }
            // 13.10
            if (expanded_value.path.keys.empty() && expanded_value.keyword_values.empty()) {
                continue;
            }
            // 13.11
            if (term_definition != nullptr && term_definition->has_container_mapping(ContainerMapping::List) && !is_list_object(v, p.active_ctx)) {
                expanded_value.as_list = true;
            }
            // 13.12
            if (term_definition != nullptr && term_definition->has_container_mapping(ContainerMapping::Graph)
                && !term_definition->has_container_mapping(ContainerMapping::Id) && !term_definition->has_container_mapping(ContainerMapping::Index)) {
                if (v.type() == simdjson::ondemand::json_type::array) {
                    expanded_value.as_multiple_graphs = true;
                } else {
                    expanded_value.as_graph = true;
                }
            }
            // 13.13
            if (term_definition != nullptr && term_definition->is_reverse_property) {
                expanded_value.is_reverse = !p.reverse;
            }
            if (!expanded_value.path.keys.empty() || !expanded_value.keyword_values.empty()) {
                expanded_value.key = std::move(*expanded_property);
                p.result.entries.emplace_back(std::move(expanded_value));
            }
        }

        res = std::nullopt;
        return res;
    }
    bool ExpandParser::is_list_object(simdjson::ondemand::value v, Context const &active_context) {
        if (v.type() != simdjson::ondemand::json_type::object) {
            return false;
        }
        bool list = false;
        bool index = false;
        auto ob = static_cast<simdjson::ondemand::object>(v);
        for (auto kv : ob) {
            std::string_view k = kv.unescaped_key();
            auto expanded_property = context_parser.iri_expansion(active_context, k, false, true);
            if (!expanded_property.has_value()) {
                return false;
            }
            if (expanded_property->is_keyword(keyword_list)) {
                if (list) {
                    return false;
                }
                list = true;
            } else if (expanded_property->is_keyword(keyword_index)) {
                if (index) {
                    return false;
                }
                index = true;
            } else {
                return false;
            }
        }
        return list;
    }
    bool ExpandParser::is_graph_object(simdjson::ondemand::value v, Context const &active_context, std::optional<simdjson::ondemand::object> &obj_out) {
        if (v.type() != simdjson::ondemand::json_type::object) {
            return false;
        }
        bool graph = false;
        bool index = false;
        bool id = false;
        auto ob = static_cast<simdjson::ondemand::object>(v);
        obj_out = ob;
        for (auto kv : ob) {
            std::string_view k = kv.unescaped_key();
            auto expanded_property = context_parser.iri_expansion(active_context, k, false, true);
            if (!expanded_property.has_value()) {
                ob.reset();
                return false;
            }
            if (expanded_property->is_keyword(keyword_graph)) {
                if (graph) {
                    ob.reset();
                    return false;
                }
                graph = true;
            } else if (expanded_property->is_keyword(keyword_index)) {
                if (index) {
                    ob.reset();
                    return false;
                }
                index = true;
            } else if (expanded_property->is_keyword(keyword_id)) {
                if (id) {
                    ob.reset();
                    return false;
                }
                id = true;
            } else {
                ob.reset();
                return false;
            }
        }
        ob.reset();
        return graph;
    }
}  // namespace rdf4cpp::parser::json_ld