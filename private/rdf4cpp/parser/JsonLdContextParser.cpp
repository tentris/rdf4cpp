#include "JsonLdContextParser.hpp"

#include <dice/template-library/overloaded.hpp>

#include <boost/algorithm/string/predicate.hpp>

#include <ranges>

namespace rdf4cpp::parser::json_ld {
    /**
     * Returns the href of a single HTTP Link header (RFC 8288) iff its relation is `alternate` and its type
     * `application/ld+json`, see https://www.w3.org/TR/json-ld11-api/#loaddocumentcallback step 3.
     */
    static std::optional<std::string_view> alternate_json_ld_link(std::string_view header) {
        static constexpr auto npos = std::string_view::npos;
        using boost::algorithm::iequals;

        auto const trim = [](std::string_view s) {
            auto const b = s.find_first_not_of(" \t\"");
            return b == npos ? std::string_view{} : s.substr(b, s.find_last_not_of(" \t\"") - b + 1);
        };

        auto const open = header.find('<');
        auto const close = header.find('>', open);
        if (open == npos || close == npos) {
            return std::nullopt;
        }
        auto const href = header.substr(open + 1, close - open - 1);

        bool alternate = false;
        bool json_ld = false;
        for (auto const param_range : std::views::split(header.substr(close + 1), ';')) {
            std::string_view const param{param_range};
            auto const eq = param.find('=');
            if (eq == npos) {
                continue;
            }
            auto const name = trim(param.substr(0, eq));
            auto const value = trim(param.substr(eq + 1));

            if (iequals(name, "rel")) {
                // rel holds a space separated list of relation types
                for (auto const r : std::views::split(value, ' ')) {
                    alternate |= iequals(std::string_view{r}, "alternate");
                }
            } else if (iequals(name, "type")) {
                json_ld = iequals(value, "application/ld+json");
            }
        }

        return alternate && json_ld ? std::optional{href} : std::nullopt;
    }

    std::expected<RemoteContextCache::ResolveResult, ParsingError> RemoteContextCache::resolve(std::string_view url, ContextParser &parser) {
        auto it = contexts.find(url);
        if (it != contexts.end()) {
            return ResolveResult{simdjson::padded_string_view{it->second.data}, it->second.final_url};
        }
        auto load_failed = [](std::string msg) {
            return std::unexpected{make_error(ParsingError::Type::RemoteContext, std::move(msg))};
        };
        try {
            auto data = parser.parse_state->request_url(url);

            if (!data.has_value()) {
                return load_failed(std::format("loading remote context failed {}", data.error()));
            }

            return dice::template_library::match(
                data->data,
                [&](ParsingState::JsonLdData &json_ld) -> std::expected<ResolveResult, ParsingError> {
                    if (auto err = parser.validate_json(simdjson::pad(json_ld.data)); err.has_value()) {
                        return std::unexpected{std::move(*err)};
                    }

                    if (data->final_url != url && !data->final_url.empty()) {
                        // redirected. Need to store context under both origin and redirected URL.
                        auto [e, _] = contexts.emplace(
                            std::piecewise_construct,
                            std::forward_as_tuple(data->final_url),
                            std::forward_as_tuple(json_ld.data, data->final_url)
                        );
                        simdjson::pad(e->second.data);
                    }

                    auto [e, _] = contexts.emplace(
                        std::piecewise_construct,
                        std::forward_as_tuple(url),
                        std::forward_as_tuple(std::move(json_ld.data), std::move(data->final_url))
                    );

                    return ResolveResult{simdjson::pad(e->second.data), e->second.final_url};
                },
                [&](ParsingState::OtherData const &other_data) -> std::expected<ResolveResult, ParsingError> {
                    // the document is not json-ld, the server may have provided an alternative through the link header
                    // https://www.w3.org/TR/json-ld11-api/#loaddocumentcallback step 4
                    std::optional<std::string_view> href;
                    for (auto const &header : other_data.link_headers) {
                        if (href = alternate_json_ld_link(header); href.has_value()) {
                            break;
                        }
                    }
                    if (!href.has_value()) {
                        return load_failed("loading remote context failed: not json-ld");
                    }
                    // alternate links pointing at each other would loop forever
                    if (!parser.stack_limiter.check()) {
                        return std::unexpected{make_error(ParsingError::Type::LimitExceeded, "loading remote context failed: too many alternate links")};
                    }
                    parser.set_resolution_base(data->final_url.empty() ? url : data->final_url);
                    std::string const redirected_url{parser.parse_state->iri_factory.from_maybe_relative_as_string(*href)};
                    auto result = resolve(redirected_url, parser);
                    if (!result.has_value()) {
                        return std::unexpected{std::move(result.error())};
                    }
                    // the document is cached only under redirected_url so far. Like for a redirect, a second
                    // reference to url (for example in the next node object) must hit the cache and not the server.
                    auto [e, _] = contexts.emplace(url, contexts.find(redirected_url)->second);
                    simdjson::pad(e->second.data);
                    return *result;
                }
            );
        } catch (std::exception const &e) {
            return load_failed(std::format("loading remote context failed {}", e.what()));
        } catch (...) {
            return load_failed("loading remote context failed with unknown exception");
        }
    }

    void ContextParser::set_resolution_base(std::string_view const base) {
        if (parse_state->iri_factory.get_base() == base) {
            return;
        }
        return parse_state->iri_factory.set_base(base);
    }

    std::expected<Context, ContextParser::error_type> ContextParser::parse_context(simdjson::ondemand::value local_context, params::ParseContextParams p) {
        // https://www.w3.org/TR/json-ld11-api/#context-processing-algorithm
        // 1
        std::expected<Context, error_type> result{p.active_context};

        auto remote_ctx_empty = p.remote_contexts.empty();

        if (!stack_limiter.check()) {
            result = std::unexpected{make_error(ParsingError::Type::LimitExceeded, "stack limit")};
            return result;
        }

        auto handle_url = [&](std::string_view &url, std::string &url_keepalive, std::string_view error_msg) {
            try {
                if (IRIView{url}.is_relative()) {
                    set_resolution_base(p.base_url);
                    url_keepalive = parse_state->iri_factory.from_maybe_relative_as_string(url);
                    url = url_keepalive;
                } else if (!datatypes::registry::relaxed_parsing_mode) {
                    IRIView{url}.quick_validate();
                }
            }
            catch (InvalidIRI const&) {
                result = std::unexpected{make_error(ParsingError::Type::BadIri, std::string(error_msg))};
                return true;
            }
            return false;
        };

        auto handle_ctx = [&](simdjson::ondemand::object o) {
            std::optional<simdjson::ondemand::parser> import_parser = std::nullopt;
            std::optional<simdjson::ondemand::document> import_doc = std::nullopt;
            std::optional<simdjson::ondemand::object> import_obj = std::nullopt;
            {  // 5.5
                auto [c, v] = try_get_field<double>(o, keyword_version);
                if (c != simdjson::NO_SUCH_FIELD && (c != simdjson::SUCCESS || v != 1.1)) {
                    result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid @version value")};
                    return true;
                }
            }
            {  // 5.6
                auto [c, url] = try_get_field<std::string_view>(o, keyword_import);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid @import value")};
                        return true;
                    }

                    std::string url_keepalive{};
                    if (handle_url(url, url_keepalive, "loading remote context failed")) {
                        return true;
                    }

                    // resolve already checked the json
                    auto resolved = remote_context_cache.resolve(url, *this);
                    if (!resolved.has_value()) {
                        result = std::unexpected{std::move(resolved.error())};
                        return true;
                    }

                    import_parser = simdjson::ondemand::parser{};
                    import_doc = simdjson::ondemand::document{};
                    if (import_parser->allocate(resolved->data.size() * BufferSizeMult) != simdjson::SUCCESS) {
                        result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "failed to allocate parser")};
                        return true;
                    }
                    if (import_parser->iterate(resolved->data).get(*import_doc) != simdjson::SUCCESS) {
                        result = std::unexpected{make_error(ParsingError::Type::RemoteContext, "loading remote context failed")};
                        return true;
                    }
                    auto ctx = import_doc->find_field(keyword_context).get_object();
                    if (!ctx.has_value()) {
                        result = std::unexpected{make_error(ParsingError::Type::RemoteContext, "invalid remote context")};
                        return true;
                    }
                    import_obj = *ctx;
                    auto import_again = (*import_obj)[keyword_import]; // NOLINT(*-pro-bounds-avoid-unchecked-container-access)
                    if (import_again.has_value()) {
                        result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid context entry")};
                        return true;
                    }
                }
            }
            if (remote_ctx_empty) {  // 5.7
                auto [c, v] = try_get_optional_field<std::string_view>(o, import_obj, keyword_base);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid base IRI")};
                        return true;
                    }
                    if (!v.has_value()) {
                        result->base_iri = "";
                    } else {
                        try {
                            if (IRIView{*v}.is_relative()) {
                                set_resolution_base(result->base_iri);
                                result->base_iri = parse_state->iri_factory.from_maybe_relative_as_string(*v);
                            } else {
                                IRIView{*v}.quick_validate();
                                result->base_iri = *v;
                            }
                        } catch (InvalidIRI const &ii) {
                            result = std::unexpected{make_error(ParsingError::Type::BadSyntax, std::format("invalid base IRI: {}", ii.what()))};
                            return true;
                        } catch (...) {
                            result = std::unexpected{make_error(ParsingError::Type::Internal, "unknown internal error")};
                            return true;
                        }
                    }
                }
            }
            std::vector<TermDefinition> previous_terms{};
            {  // 5.12/5.13 part 1
                auto iterate = [&](simdjson::ondemand::object obj) {
                    obj.reset();
                    for (auto x : obj) {
                        std::string_view key = x.escaped_key();
                        static constexpr std::array check = {
                            keyword_base,
                            keyword_direction,
                            keyword_import,
                            keyword_language,
                            keyword_propagate,
                            keyword_protected,
                            keyword_version,
                            keyword_vocab};
                        if (std::ranges::any_of(check, [&](std::string_view v) {
                                return key == v;
                            })) {
                            continue;
                        }
                        auto i = result->try_find_term_for_parse(key);
                        if (i == nullptr) {
                            result->emplace_term(key);
                        } else if (i->parse_state != ParseState::NotStarted) {
                            if (!i->ignored) {
                                previous_terms.emplace_back(std::move(*i));
                                std::ranges::sort(previous_terms, {}, &TermDefinition::key);
                            }
                            *i = TermDefinition{key};
                        }
                    }
                };
                iterate(o);
                if (import_obj.has_value()) {
                    iterate(*import_obj);
                }
            }
            // belongs to 5.13, but its value is needed here
            auto [ec_protected, prot] = try_get_field<bool>(o, import_obj, keyword_protected);
            {  // 5.8
                auto [c, v] = try_get_optional_field<std::string_view>(o, import_obj, keyword_vocab);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid vocab mapping")};
                        return true;
                    }
                    if (!v.has_value()) {
                        result->vocab = std::nullopt;
                    } else {
                        // according to the spec, iri_expansion is not supposed to access locally defined terms, but https://json-ld.org/playground/ does.
                        // we match it here.
                        params::ParseContextIRIExpansionParams p_ctx{
                            .active_context = *result,
                            .local_context = o,
                            .local_context_merge = import_obj,
                            .previous_terms = previous_terms,
                            .base_url = p.base_url,
                            .remote_contexts = p.remote_contexts,
                            .is_protected = prot,
                            .override_protected = p.override_protected,
                        };
                        auto r = iri_expansion(result.value(), v, true, true, nullptr, &p_ctx);
                        if (!r.has_value() || r->type != IRIMappingType::IRI) {  // a blank node as @vocab is deprecated, not removed
                            result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid vocab mapping")};
                            return true;
                        }
                        result->vocab = std::move(r->data);
                    }
                }
            }
            {  // 5.9
                auto [c, v] = try_get_optional_field<std::string_view>(o, import_obj, keyword_language);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid default language")};
                        return true;
                    }
                    if (!v.has_value()) {
                        result->language = Null{};
                    } else {
                        result->language = std::string(*v);
                    }
                }
            }
            {  // 5.10
                auto [c, v] = try_get_optional_field<std::string_view>(o, import_obj, keyword_direction);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid base direction")};
                        return true;
                    }
                    if (!v.has_value()) {
                        result->base_direction = BaseDirection::None;
                    } else {
                        auto bd = try_parse_base_direction(*v);
                        if (bd.has_value()) {
                            result->base_direction = *bd;
                        } else {
                            result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid base direction")};
                            return true;
                        }
                    }
                }
            }
            {  // 5.11
                auto [c, v] = try_get_field<bool>(o, import_obj, keyword_propagate);
                if (c != simdjson::NO_SUCH_FIELD && c != simdjson::SUCCESS) {
                    result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid @propagate value")};
                    return true;
                }
                // @propagate is only validated here, parse_local_context applies it
            }
            {  // 5.13
                if (ec_protected != simdjson::NO_SUCH_FIELD) {
                    if (ec_protected != simdjson::SUCCESS) {
                        result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid @protected value")};
                        return true;
                    }
                } else {
                    prot = false;
                }

                for (auto &term : result->terms) {
                    auto e = parse_context_term({
                        .local_context = o,
                        .local_context_merge = import_obj,
                        .active_context = *result,
                        .term = term,
                        .previous_terms = previous_terms,
                        .base_iri = p.base_iri,
                        .base_url = p.base_url,
                        .remote_contexts = p.remote_contexts,
                        .is_protected = prot,
                        .override_protected = p.override_protected,
                    });
                    if (e.has_value()) {
                        result = std::unexpected{e.value()};
                        return true;
                    }
                }
            }
            return false;
        };

        auto handle_null = [&]() -> std::expected<Context, error_type> {
            if (!p.override_protected) {
                for (auto const &t : p.active_context.terms) {
                    if (t.is_protected && !t.ignored) {
                        result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid context nullification")};
                        return result;
                    }
                }
            }
            return Context{
                .base_iri{original_base_iri},
                .previous_context = p.propagate ? nullptr : result->previous_context,
            };
        };

        auto handle_remote = [&](std::string_view url) -> bool {
            // 5.2.1
            std::string url_keepalive{};
            if (handle_url(url, url_keepalive, "loading document failed")) {
                return true;
            }

            // 5.2.2
            if (!p.validate_scoped_contexts && std::ranges::contains(p.remote_contexts, url)) {
                return false;
            }

            // 5.2.3
            if (p.remote_contexts.size() > parse_state->remote_context_size_limit || p.number_of_remote_contexts > parse_state->remote_context_size_limit) {
                result = std::unexpected{make_error(ParsingError::Type::LimitExceeded, "context overflow")};
                return true;
            }
            p.remote_contexts.emplace_back(url);
            ++p.number_of_remote_contexts;

            // 5.2.4 & 5.2.5
            auto resolved = remote_context_cache.resolve(url, *this);
            if (!resolved.has_value()) {
                result = std::unexpected{std::move(resolved.error())};
                return true;
            }
            if (!resolved->final_url.empty()) {
                url = resolved->final_url;
            }

            // 5.2.6
            Context outer = std::move(*result);
            result = parse_local_context(resolved->data, {
                .active_context = outer,
                .base_iri = p.base_iri,
                .base_url = url,
                .remote_contexts = p.remote_contexts,
                .override_protected = p.override_protected,
                .propagate = p.propagate,
                .validate_scoped_contexts = p.validate_scoped_contexts,
                .is_remote_context = true,
                .number_of_remote_contexts = p.number_of_remote_contexts,
            });
            if (result.has_value() && result->previous_context == &outer) {
                for (auto &t : outer.terms) {
                    t.needs_context_check = false;
                    t.active_remote_contexts.clear();
                }
                result->previous_context = &context_storage.emplace_front(std::move(outer));
            }

            return !result.has_value();
        };

        if (local_context.type() == simdjson::ondemand::json_type::object) {
            // 2 & 3
            simdjson::ondemand::object const o = local_context.get_object();
            auto [c, prop] = try_get_field<bool>(o, keyword_propagate);
            bool const actual_propagate = c == simdjson::SUCCESS ? prop : p.propagate;
            if (!actual_propagate && result->previous_context == nullptr) {
                result->previous_context = &p.active_context;
            }
            // an invalid @propagate value is reported by handle_ctx below

            handle_ctx(o);  // 4
        } else if (local_context.is_scalar() && local_context.type() == simdjson::ondemand::json_type::null) { // 5.1
            if (!local_context.is_null().has_value()) {
                result = std::unexpected{make_error(ParsingError::Type::BadSyntax,"invalid context (broken atom)")};
                return result;
            }
            result = handle_null();
            return result;
        } else if (local_context.type() == simdjson::ondemand::json_type::string) {  // 5.2
            // a string names a remote context, the same case as inside the array below
            handle_remote(*local_context.get_string());
        } else {
            if (!p.propagate && result->previous_context == nullptr) {
                result->previous_context = &p.active_context;
            }
            simdjson::ondemand::array a{};
            if (local_context.get(a) != simdjson::SUCCESS) {
                result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid local context")};
                return result;
            }
            for (auto v : a) {
                switch (v.type()) {
                    case simdjson::ondemand::json_type::null:  // 5.1
                    {
                        if (!v.is_null().has_value()) {
                            result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid context nullification (broken null)")};
                            return result;
                        }
                        result = handle_null();
                        if (!result.has_value()) {
                            return result;
                        }
                        break;
                    }
                    case simdjson::ondemand::json_type::object:  // 5.4
                        if (handle_ctx(v.get_object())) {
                            return result;
                        }
                        break;
                    case simdjson::ondemand::json_type::string:  // 5.2
                    {
                        if (handle_remote(*v.get_string()))
                            return result;
                        break;
                    }
                    default:  // 5.3
                        result = std::unexpected{make_error(ParsingError::Type::BadSyntax, "invalid local context")};
                        return result;
                }
            }
        }

        // scoped contexts are validated after the whole context is parsed, so that they can
        // refer to terms defined later in the same context
        // moved here from https://www.w3.org/TR/json-ld11-api/#create-term-definition 21.3
        //
        // a term that a later entry of the same context array defines again or removes (for example `null`)
        // is no longer in `result` here, so its scoped context is never checked
        if (result.has_value() && !p.is_remote_context) {
            std::vector<TermDefinition*> to_check{};
            for (auto &t : result->terms) {
                if (t.needs_context_check) {
                    if (!std::ranges::any_of(to_check, [&](const TermDefinition *e) {
                        return e->context == t.context && e->active_remote_contexts == t.active_remote_contexts;
                    }))
                    {
                        to_check.push_back(&t);
                    }
                    else {
                        t.active_remote_contexts.clear();
                    }
                    t.needs_context_check = false;
                }
            }

            for (auto *t : to_check) {
                if (t->context.has_value()) {
                    auto lc = parse_local_context(simdjson::padded_string_view{t->context->context}, {
                        .active_context = *result,
                        .base_iri = p.base_iri,
                        .base_url = t->context->base_url,
                        .remote_contexts = std::move(t->active_remote_contexts),
                        .override_protected = true,
                        .validate_scoped_contexts = false,
                        .number_of_remote_contexts = p.number_of_remote_contexts,
                    });
                    t->active_remote_contexts.clear();
                    if (!lc.has_value()) {
                        result = std::unexpected(make_error(ParsingError::Type::BadSyntax, std::format("invalid scoped context ({})", lc.error().message)));
                        return result;
                    }
                }
            }
        }

        return result;
    }

    std::optional<ContextParser::error_type> ContextParser::json_validation_result_to_error(simdjson::error_code const ec, ParsingError::Type const type, std::string_view const message) {
        if (ec == simdjson::SUCCESS) {
            return std::nullopt;
        }
        if (ec == simdjson::DEPTH_ERROR) {
            // only our stack limiter returns DEPTH_ERROR
            return make_error(ParsingError::Type::LimitExceeded, "stack limit");
        }
        return make_error(type, std::format("{} {}", message, simdjson::error_message(ec)));
    }

    std::optional<ContextParser::error_type> ContextParser::finish_object(simdjson::ondemand::object &ob) {
        ob.reset();
        return json_validation_result_to_error(validate_json(ob));
    }

    std::optional<ContextParser::error_type> ContextParser::parse_context_term(params::ParseContextTermParams p) {
        std::optional<error_type> res;

        if (!stack_limiter.check()) {
            res = make_error(ParsingError::Type::LimitExceeded, "stack limit");
            return res;
        }

        // https://www.w3.org/TR/json-ld11-api/#create-term-definition
        // 1
        if (p.term.parse_state == ParseState::Done) {
            res = std::nullopt;
            return res;
        }
        if (p.term.parse_state == ParseState::InProgress) {
            res = make_error(ParsingError::Type::BadSyntax, "cyclic IRI mapping");
            return res;
        }

        // 2
        if (p.term.key.empty()) {
            res = make_error(ParsingError::Type::BadSyntax, "invalid term definition (empty term)");
            return res;
        }
        p.term.parse_state = ParseState::InProgress;

        // 3
        auto [value_ec, value] = try_get_field<simdjson::ondemand::value>(p.local_context, p.local_context_merge, p.term.key);
        if (value_ec != simdjson::SUCCESS) {
            res = make_error(ParsingError::Type::BadSyntax, "unknown key?");  // should not happen
            return res;
        }

        // 6 (out of order, because type gets handled differently)
        TermDefinition const *previous_definition = nullptr;
        {
            // previous_terms is sorted by key at the end of 5.12
            auto i = std::ranges::lower_bound(p.previous_terms, p.term.key, {}, &TermDefinition::key);
            if (i != p.previous_terms.end() && i->key == p.term.key) {
                previous_definition = &*i;
            }
        }

        auto check_protected = [&]() -> std::optional<error_type> {
            if (!p.override_protected && previous_definition != nullptr && previous_definition->is_protected) {
                if (static_cast<TermDefinitionBase const &>(p.term) != static_cast<TermDefinitionBase const &>(*previous_definition)) {
                    return make_error(ParsingError::Type::BadSyntax, "protected term redefinition");
                }
                p.term = *previous_definition;
            }
            return std::nullopt;
        };

        // 4
        if (p.term.key == keyword_type) {
            p.term.is_protected = p.is_protected;
            simdjson::ondemand::object ob;
            if (value.get(ob) != simdjson::SUCCESS) {
                res = make_error(ParsingError::Type::BadSyntax, "keyword redefinition (@type mapped to non-map)");
                return res;
            }
            bool any = false;
            for (auto t : ob) {
                std::string_view const k = t.escaped_key();
                if (k == keyword_container) {
                    std::string_view v;
                    if (t.value().get(v) != simdjson::SUCCESS || v != keyword_set) {
                        res = make_error(ParsingError::Type::BadSyntax, "keyword redefinition (@type invalid @container)");
                        return res;
                    }
                    p.term.container_mapping |= ContainerMapping::Set;
                    any = true;
                } else if (k == keyword_protected) {
                    bool v;
                    if (t.value().get(v) != simdjson::SUCCESS) {
                        res = make_error(ParsingError::Type::BadSyntax, "keyword redefinition (@type invalid @protected)");
                        return res;
                    }
                    p.term.is_protected = v;
                    any = true;
                } else {
                    res = make_error(ParsingError::Type::BadSyntax, std::format("keyword redefinition (@type invalid entry: {})", k));
                    return res;
                }
            }
            if (!any) {
                res = make_error(ParsingError::Type::BadSyntax, "keyword redefinition (empty @type)");
                return res;
            }
            p.term.parse_state = ParseState::Done;
            res = check_protected();
            return res;
        }

        // 5
        if (is_keyword(p.term.key)) {
            res = make_error(ParsingError::Type::BadSyntax, std::format("keyword redefinition ({})", p.term.key));
            return res;
        }

        auto handle_id = [&](std::optional<std::string_view> v) -> std::optional<error_type> {
            if (!v.has_value()) {
                p.term.iri_mapping = {};
            } else if (looks_like_keyword(*v) && !is_keyword(*v)) {
                // 14.2.3, a value with the form of a keyword leaves the term without a definition
                p.term.ignored = true;
                p.term.parse_state = ParseState::Done;
                return std::nullopt;
            } else {
                params::ParseContextIRIExpansionParams p_ctx{
                    .active_context = p.active_context,
                    .local_context = p.local_context,
                    .local_context_merge = p.local_context_merge,
                    .previous_terms = p.previous_terms,
                    .base_url = p.base_url,
                    .remote_contexts = p.remote_contexts,
                    .is_protected = p.is_protected,
                    .override_protected = p.override_protected,
                };
                auto ex = iri_expansion(p.active_context, v, false, true, v == p.term.key ? &p.term : nullptr, &p_ctx);
                if (!ex.has_value()) {
                    return ex.error();
                }
                if (ex->type != IRIMappingType::IRI && ex->type != IRIMappingType::BlankNode && ex->type != IRIMappingType::Keyword) {
                    return make_error(ParsingError::Type::BadSyntax, "invalid IRI mapping (@id not IRI, bn or keyword)");
                }
                if (ex->is_keyword(keyword_context)) {
                    return make_error(ParsingError::Type::BadSyntax, "invalid keyword alias (to @context)");
                }
                p.term.iri_mapping = *ex;

                bool const has_slash = p.term.key.find('/') != std::string::npos;
                // a colon anywhere but as first or last character makes the key a compact IRI,
                // so the part to search in drops the first and the last character
                std::string_view colon_check_part = p.term.key;
                colon_check_part = colon_check_part.substr(0, colon_check_part.length() - 1);
                if (!colon_check_part.empty()) {
                    colon_check_part = colon_check_part.substr(1);
                }
                bool const has_colon = colon_check_part.find(':') != std::string_view::npos;
                if (has_colon || has_slash) {
                    p.term.parse_state = ParseState::Done;
                    params::ParseContextIRIExpansionParams p_ctx2{
                        .active_context = p.active_context,
                        .local_context = p.local_context,
                        .local_context_merge = p.local_context_merge,
                        .previous_terms = p.previous_terms,
                        .base_url = p.base_url,
                        .remote_contexts = p.remote_contexts,
                        .is_protected = p.is_protected,
                        .override_protected = p.override_protected,
                    };
                    if (iri_expansion(p.active_context, p.term.key, false, true, &p.term, &p_ctx2) != p.term.iri_mapping) {
                        return make_error(ParsingError::Type::BadSyntax, "invalid IRI mapping (@id)");
                    }
                } else if (p.term.is_simple) {
                    bool const iri = !p.term.iri_mapping.data.empty() && p.term.iri_mapping.type == IRIMappingType::IRI && std::string_view(":/?#[]@").find(p.term.iri_mapping.data.at(p.term.iri_mapping.data.length() - 1)) != std::string::npos;
                    if (iri || p.term.iri_mapping.type == IRIMappingType::BlankNode) {
                        p.term.is_prefix = true;
                    }
                }
            }
            return std::nullopt;
        };

        bool skip_object = false;
        // 7
        auto val_null = value.is_null();
        if (!val_null.has_value()) {
            res = make_error(ParsingError::Type::BadSyntax, "invalid term definition (broken atom)");
            return res;
        }
        if (*val_null) {
            p.term.is_protected = p.is_protected;
            res = handle_id(std::nullopt);
            if (res.has_value()) {
                return res;
            }
            skip_object = true;
        }

        // 8
        if (value.is_string()) {
            p.term.is_simple = true;
            p.term.is_protected = p.is_protected;
            res = handle_id(static_cast<std::string_view>(value));
            if (res.has_value() || p.term.ignored) {
                return res;
            }
            skip_object = true;
        }

        if (!skip_object) {
            // 9
            simdjson::ondemand::object ob;
            if (value.get(ob) != simdjson::SUCCESS) {
                res = make_error(ParsingError::Type::BadSyntax, "invalid term definition (value not null, string or map)");
                return res;
            }

            // 10
            p.term.is_simple = false;
            p.term.is_protected = p.is_protected;

            {  // 11
                auto [c, v] = try_get_field<bool>(ob, keyword_protected);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid @protected value");
                        return res;
                    }
                    p.term.is_protected = v;
                }
            }

            bool has_type = false;
            {  // 12
                auto [c, v] = try_get_field<std::string_view>(ob, keyword_type);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid type mapping");
                        return res;
                    }
                    params::ParseContextIRIExpansionParams p_ctx{
                        .active_context = p.active_context,
                        .local_context = p.local_context,
                        .local_context_merge = p.local_context_merge,
                        .previous_terms = p.previous_terms,
                        .base_url = p.base_url,
                        .remote_contexts = p.remote_contexts,
                        .is_protected = p.is_protected,
                        .override_protected = p.override_protected,
                    };
                    auto type = iri_expansion(p.active_context, v, false, true, nullptr, &p_ctx);
                    if (!type.has_value()) {
                        res = type.error();
                        return res;
                    }
                    if (type->type != IRIMappingType::Keyword && type->type != IRIMappingType::IRI) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid type mapping (not IRI or keyword)");
                        return res;
                    }
                    static constexpr std::array invalid = {keyword_json, keyword_none, keyword_id, keyword_vocab};
                    if (type->type == IRIMappingType::Keyword && !std::ranges::any_of(invalid, [&](std::string_view a) {
                            return a == type->data;
                        })) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid type mapping (invalid keyword)");
                        return res;
                    }
                    p.term.type_mapping = std::move(type->data);
                    has_type = true;
                }
            }

            {  // 13
                auto [c, v] = try_get_field<std::string_view>(ob, keyword_reverse);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid IRI mapping (@reverse)");
                        return res;
                    }
                    auto [nc, va] = try_get_field<simdjson::ondemand::value>(ob, keyword_id);
                    if (nc != simdjson::NO_SUCH_FIELD) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid reverse property (contains id)");
                        return res;
                    }
                    std::tie(nc, va) = try_get_field<simdjson::ondemand::value>(ob, keyword_nest);
                    if (nc != simdjson::NO_SUCH_FIELD) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid reverse property (contains nest)");
                        return res;
                    }

                    if (looks_like_keyword(v) && !is_keyword(v)) {
                        // 13.4, a value with the form of a keyword leaves the term without a definition.
                        // defined is not set to true, so another visit of the term is a cyclic IRI mapping (1)
                        p.term.ignored = true;
                        res = finish_object(ob);
                        return res;
                    }

                    params::ParseContextIRIExpansionParams p_ctx{
                        .active_context = p.active_context,
                        .local_context = p.local_context,
                        .local_context_merge = p.local_context_merge,
                        .previous_terms = p.previous_terms,
                        .base_url = p.base_url,
                        .remote_contexts = p.remote_contexts,
                        .is_protected = p.is_protected,
                        .override_protected = p.override_protected,
                    };
                    auto r = iri_expansion(p.active_context, v, false, true, nullptr, &p_ctx);
                    if (!r.has_value()) {
                        res = r.error();
                        return res;
                    }
                    if (r->type != IRIMappingType::IRI && r->type != IRIMappingType::BlankNode) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid IRI mapping (in @reverse)");
                        return res;
                    }
                    p.term.iri_mapping = *r;


                    auto [c_cont, v_cont] = try_get_field<simdjson::ondemand::value>(ob, keyword_container);
                    if (c_cont != simdjson::NO_SUCH_FIELD) {
                        if (c_cont != simdjson::SUCCESS) {
                            res = make_error(ParsingError::Type::BadSyntax, "invalid reverse property");
                            return res;
                        }
                        auto v_cont_null = v_cont.is_null();
                        if (!v_cont_null.has_value()) {
                            res = make_error(ParsingError::Type::BadSyntax, "invalid reverse property (broken atom)");
                            return res;
                        }
                        if (*v_cont_null) {
                            p.term.container_mapping = ContainerMapping::None;
                        } else {
                            std::string_view cont;
                            if (v_cont.get(cont) != simdjson::SUCCESS) {
                                res = make_error(ParsingError::Type::BadSyntax, "invalid reverse property");
                                return res;
                            }
                            if (cont != keyword_set && cont != keyword_index) {
                                res = make_error(ParsingError::Type::BadSyntax, "invalid reverse property");
                                return res;
                            }
                            p.term.container_mapping = keyword_to_container_mapping(cont);
                        }
                    }

                    // a reverse property returns here, so the protected redefinition check of step 26
                    // does not apply to it
                    p.term.is_reverse_property = true;
                    p.term.parse_state = ParseState::Done;
                    res = finish_object(ob);
                    return res;
                }
            }
            {  // 14
                auto [c, v] = try_get_optional_field<std::string_view>(ob, keyword_id);
                if (c != simdjson::NO_SUCH_FIELD && v != p.term.key) {
                    if (c != simdjson::SUCCESS) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid IRI mapping (@id)");
                        return res;
                    }
                    res = handle_id(v);
                    if (res.has_value()) {
                        return res;
                    }
                    if (p.term.ignored) {
                        // 14.2.2 returns for an ignored term, so steps 19 to 27 do not check the other entries
                        res = finish_object(ob);
                        return res;
                    }
                } else {
                    {  // 15
                        auto const colon_pos = std::string_view(p.term.key).substr(1).find(':');
                        if (colon_pos != std::string_view::npos) {
                            auto prefix = std::string_view(p.term.key).substr(0, colon_pos + 1);
                            auto* other_term = p.active_context.try_find_term(prefix);
                            if (other_term != nullptr) {
                                res = parse_context_term({
                                    .local_context = p.local_context,
                                    .local_context_merge = p.local_context_merge,
                                    .active_context = p.active_context,
                                    .term = *other_term,
                                    .previous_terms = p.previous_terms,
                                    .base_iri = p.base_iri,
                                    .base_url = p.base_url,
                                    .remote_contexts = p.remote_contexts,
                                    .is_protected = p.is_protected,
                                    .override_protected = p.override_protected,
                                });
                                if (res.has_value()) {
                                    return res;
                                }
                                if (other_term->ignored) {
                                    other_term = nullptr;
                                }
                            }
                            if (other_term != nullptr) {
                                p.term.iri_mapping = other_term->iri_mapping;
                                p.term.iri_mapping.data.append(std::string_view(p.term.key).substr(colon_pos + 2));
                            } else {
                                p.term.iri_mapping.data = p.term.key;
                                p.term.iri_mapping.type = p.term.key.starts_with("_:") ? IRIMappingType::BlankNode : IRIMappingType::IRI;
                            }
                        }
                        // 16
                        else if (std::string_view(p.term.key).find('/') != std::string_view::npos) {
                            params::ParseContextIRIExpansionParams p_ctx{
                                .active_context = p.active_context,
                                .local_context = p.local_context,
                                .local_context_merge = p.local_context_merge,
                                .previous_terms = p.previous_terms,
                                .base_url = p.base_url,
                                .remote_contexts = p.remote_contexts,
                                .is_protected = p.is_protected,
                                .override_protected = p.override_protected,
                            };
                            auto m = iri_expansion(p.active_context, p.term.key, false, true, nullptr, &p_ctx);
                            if (!m.has_value()) {
                                res = m.error();
                                return res;
                            }
                            if (m->type != IRIMappingType::IRI) {
                                res = make_error(ParsingError::Type::BadSyntax, "invalid IRI mapping");
                                return res;
                            }
                            p.term.iri_mapping = *m;
                        }
                        // 17
                        else if (p.term.key == keyword_type) {
                            p.term.iri_mapping.data = keyword_type;
                            p.term.iri_mapping.type = IRIMappingType::Keyword;
                        }
                        // 18
                        else if (p.active_context.vocab.has_value()) {
                            p.term.iri_mapping.data = *p.active_context.vocab;
                            p.term.iri_mapping.data.append(p.term.key);
                            p.term.iri_mapping.type = IRIMappingType::IRI;
                        } else {
                            res = make_error(ParsingError::Type::BadSyntax, "invalid IRI mapping (no mapping available)");
                            return res;
                        }
                    }
                }
            }
            {  // 19
                auto [c, v] = try_get_field<simdjson::ondemand::value>(ob, keyword_container);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (v.is_string()) {
                        auto d = keyword_to_container_mapping(static_cast<std::string_view>(v));
                        if (d == ContainerMapping::None) {
                            res = make_error(ParsingError::Type::BadSyntax, "invalid container mapping");
                            return res;
                        }
                        p.term.container_mapping = d;
                    } else {
                        simdjson::ondemand::array a;
                        if (v.get(a) != simdjson::SUCCESS) {
                            res = make_error(ParsingError::Type::BadSyntax, "invalid container mapping");
                            return res;
                        }
                        p.term.container_mapping = ContainerMapping::None;
                        for (auto w : a) {
                            std::string_view x;
                            if (w.get(x) != simdjson::SUCCESS) {
                                res = make_error(ParsingError::Type::BadSyntax, "invalid container mapping");
                                return res;
                            }
                            auto container_mapping = keyword_to_container_mapping(x);
                            if (container_mapping == ContainerMapping::None) {
                                res = make_error(ParsingError::Type::BadSyntax, "invalid container mapping");
                                return res;
                            }
                            p.term.container_mapping |= container_mapping;
                        }
                    }
                    if (p.term.container_mapping == ContainerMapping::None) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid container mapping");
                        return res;
                    }
                    if (p.term.container_mapping_size() > 1) {
                        auto only = [&](std::initializer_list<ContainerMapping> x) {
                            ContainerMapping check = ContainerMapping::None;
                            for (auto e : x) {
                                check |= e;
                            }
                            return (p.term.container_mapping & ~check) == ContainerMapping::None;
                        };
                        bool graph = p.term.has_container_mapping(ContainerMapping::Graph);
                        if (graph) {
                            auto id = p.term.has_container_mapping(ContainerMapping::Id);
                            auto index = p.term.has_container_mapping(ContainerMapping::Index);
                            // @graph needs exactly one of @id and @index
                            if (index == id) {
                                graph = false;
                            } else {
                                graph = only({ContainerMapping::Graph, ContainerMapping::Id, ContainerMapping::Index, ContainerMapping::Set});
                            }
                        }
                        bool set = p.term.has_container_mapping(ContainerMapping::Set);
                        if (set) {
                            set = only({ContainerMapping::Set, ContainerMapping::Index, ContainerMapping::Graph, ContainerMapping::Id, ContainerMapping::Type, ContainerMapping::Language});
                        }
                        if (!set && !graph) {
                            res = make_error(ParsingError::Type::BadSyntax, "invalid container mapping");
                            return res;
                        }
                    }
                    if (p.term.has_container_mapping(ContainerMapping::Type)) {
                        if (!p.term.type_mapping.has_value()) {
                            p.term.type_mapping = keyword_id;
                        }
                        if (p.term.type_mapping != keyword_id && p.term.type_mapping != keyword_vocab) {
                            res = make_error(ParsingError::Type::BadSyntax, "invalid type mapping");
                            return res;
                        }
                    }
                }
            }
            {  // 20
                auto [c, v] = try_get_field<std::string_view>(ob, keyword_index);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid term definition");
                        return res;
                    }
                    if (!p.term.has_container_mapping(ContainerMapping::Index)) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid term definition");
                        return res;
                    }
                    params::ParseContextIRIExpansionParams p_ctx{
                        .active_context = p.active_context,
                        .local_context = p.local_context,
                        .local_context_merge = p.local_context_merge,
                        .previous_terms = p.previous_terms,
                        .base_url = p.base_url,
                        .remote_contexts = p.remote_contexts,
                        .is_protected = p.is_protected,
                        .override_protected = p.override_protected,
                    };
                    auto r = iri_expansion(p.active_context, v, false, true, nullptr, &p_ctx);
                    if (!r.has_value()) {
                        res = r.error();
                        return res;
                    }
                    if (r->type != IRIMappingType::IRI) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid term definition");
                        return res;
                    }
                    p.term.index_mapping = std::move(*r);
                }
            }
            {  // 21
                auto [c, v] = try_get_field<simdjson::ondemand::value>(ob, keyword_context);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid scoped context");
                        return res;
                    }
                    auto t = *v.type();
                    std::string data = std::string{static_cast<std::string_view>(v.raw_json())};
                    if (t != simdjson::ondemand::json_type::array && t != simdjson::ondemand::json_type::object) {
                        data = std::format("[{}]", data);
                    }
                    p.term.context = {std::move(data), std::string{p.base_url}};
                    simdjson::pad(p.term.context->context);
                    // the context itself is validated at the end of context processing
                    p.term.needs_context_check = true;
                    p.term.active_remote_contexts = p.remote_contexts;
                }
            }
            if (!has_type) {  // 22
                auto [c, v] = try_get_optional_field<std::string_view>(ob, keyword_language);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid language mapping");
                        return res;
                    }
                    if (v.has_value()) {
                        p.term.language_mapping = std::string(*v);
                    } else {
                        p.term.language_mapping = Null{};
                    }
                }
            }
            if (!has_type) {  // 23
                auto [c, v] = try_get_optional_field<std::string_view>(ob, keyword_direction);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid base direction");
                        return res;
                    }
                    if (!v.has_value()) {
                        p.term.direction_mapping = BaseDirection::None;
                    } else {
                        auto bd = try_parse_base_direction(*v);
                        if (bd.has_value()) {
                            p.term.direction_mapping = *bd;
                        } else {
                            res = make_error(ParsingError::Type::BadSyntax, "invalid base direction");
                            return res;
                        }
                    }
                }
            }
            {  // 24
                auto [c, v] = try_get_field<std::string_view>(ob, keyword_nest);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid @nest value");
                        return res;
                    }
                    if (is_keyword(v) && v != keyword_nest) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid @nest value");
                        return res;
                    }
                    p.term.nest_value = v;
                }
            }
            {  // 25
                auto [c, v] = try_get_field<bool>(ob, keyword_prefix);
                if (c != simdjson::NO_SUCH_FIELD) {
                    if (c != simdjson::SUCCESS) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid @prefix value");
                        return res;
                    }
                    if (p.term.key.find_first_of("/:") != std::string::npos) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid term definition");
                        return res;
                    }
                    p.term.is_prefix = v;
                    if (v && p.term.iri_mapping.type == IRIMappingType::Keyword) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid term definition");
                        return res;
                    }
                }
            }
            {  // 26
                ob.reset();
                for (auto e : ob) {
                    static constexpr std::array invalid = {keyword_id, keyword_reverse, keyword_container, keyword_context, keyword_direction, keyword_index, keyword_language, keyword_nest, keyword_prefix, keyword_protected, keyword_type};
                    auto esc = *e.escaped_key();
                    if (!std::ranges::any_of(invalid, [&](std::string_view a) {
                            return a == esc;
                        })) {
                        res = make_error(ParsingError::Type::BadSyntax, "invalid term definition");
                        return res;
                    }
                    // with @type, steps 22 and 23 do not read @language and @direction, so simdjson does not check their json
                    if (has_type && (esc == keyword_language || esc == keyword_direction)) {
                        simdjson::ondemand::value entry_value;
                        auto ec = e.value().get(entry_value);
                        if (ec == simdjson::SUCCESS) {
                            ec = validate_json(entry_value);
                        }
                        res = json_validation_result_to_error(ec, ParsingError::Type::BadSyntax, "invalid term definition (broken json):");
                        if (res.has_value()) {
                            return res;
                        }
                    }
                }
            }
        }
        {  // 27
            res = check_protected();
            if (res.has_value()) {
                return res;
            }
        }
        // 28
        p.term.parse_state = ParseState::Done;
        res = std::nullopt;
        return res;
    }

    simdjson::error_code ContextParser::validate_json(simdjson::ondemand::object &obj) {
        for (auto field : obj) {
            std::string_view key;
            if (auto const ec = field.unescaped_key().get(key); ec != simdjson::SUCCESS) {
                return ec;
            }
            simdjson::ondemand::value v;
            if (auto const ec = field.value().get(v); ec != simdjson::SUCCESS) {
                return ec;
            }
            if (auto const ec = validate_json(v); ec != simdjson::SUCCESS) {
                return ec;
            }
        }
        return simdjson::SUCCESS;
    }

    simdjson::error_code ContextParser::validate_json(simdjson::ondemand::array &arr) {
        for (auto element : arr) {
            simdjson::ondemand::value v;
            if (auto const ec = element.get(v); ec != simdjson::SUCCESS) {
                return ec;
            }
            if (auto const ec = validate_json(v); ec != simdjson::SUCCESS) {
                return ec;
            }
        }
        return simdjson::SUCCESS;
    }

    bool ContextParser::is_json_number(std::string_view token) {
        while (!token.empty() && (token.back() == ' ' || token.back() == '\t' || token.back() == '\n' || token.back() == '\r')) {
            token.remove_suffix(1);
        }
        size_t i = 0;
        auto const digits = [&]() {
            size_t const start = i;
            while (i < token.size() && token[i] >= '0' && token[i] <= '9') {
                ++i;
            }
            return i > start;
        };
        if (i < token.size() && token[i] == '-') {
            ++i;
        }
        if (i < token.size() && token[i] == '0') {
            ++i;
        } else if (!digits()) {
            return false;
        }
        if (i < token.size() && token[i] == '.') {
            ++i;
            if (!digits()) {
                return false;
            }
        }
        if (i < token.size() && (token[i] == 'e' || token[i] == 'E')) {
            ++i;
            if (i < token.size() && (token[i] == '+' || token[i] == '-')) {
                ++i;
            }
            if (!digits()) {
                return false;
            }
        }
        return i == token.size();
    }

    simdjson::error_code ContextParser::validate_json(simdjson::ondemand::value value) {
        // the recursion needs one stack frame per nesting level, so the depth is limited
        if (!stack_limiter.check()) {
            return simdjson::DEPTH_ERROR;
        }
        simdjson::ondemand::json_type type;
        if (auto const ec = value.type().get(type); ec != simdjson::SUCCESS) {
            return ec;
        }
        switch (type) {
            case simdjson::ondemand::json_type::object: {
                simdjson::ondemand::object obj;
                if (auto const ec = value.get_object().get(obj); ec != simdjson::SUCCESS) {
                    return ec;
                }
                return validate_json(obj);
            }
            case simdjson::ondemand::json_type::array: {
                simdjson::ondemand::array arr;
                if (auto const ec = value.get_array().get(arr); ec != simdjson::SUCCESS) {
                    return ec;
                }
                return validate_json(arr);
            }
            case simdjson::ondemand::json_type::string: {
                std::string_view str;
                return value.get_string().get(str);
            }
            case simdjson::ondemand::json_type::null: {
                bool n = false;
                return value.is_null().get(n);
            }
            case simdjson::ondemand::json_type::boolean: {
                bool b = false;
                return value.get_bool().get(b);
            }
            case simdjson::ondemand::json_type::number:
                // simdjson fails on an integer above 64 bits, so this checks only the grammar of the number
                return is_json_number(value.raw_json_token()) ? simdjson::SUCCESS : simdjson::NUMBER_ERROR;
            default:
                // json_type::unknown: no json value starts with this character
                return simdjson::TAPE_ERROR;
        }
    }

    std::optional<ParsingError> ContextParser::validate_json(simdjson::padded_string_view const json) {
        auto load_failed = [](std::string msg) {
            return make_error(ParsingError::Type::RemoteContext, std::move(msg));
        };
        simdjson::ondemand::parser parser{};
        simdjson::ondemand::document doc;
        if (parser.allocate(json.size() * BufferSizeMult) != simdjson::SUCCESS) {
            return make_error(ParsingError::Type::BadSyntax, "failed to allocate parser");
        }
        if (parser.iterate(json).get(doc) != simdjson::SUCCESS) {
            return load_failed("loading remote context failed");
        }
        simdjson::ondemand::object doc_obj;
        if (auto const ec = doc.get_object().get(doc_obj); ec != simdjson::SUCCESS) {
            // 5.2.5 and 5.6.6: a json value that is no map is an invalid remote context.
            // a body that does not start like a json value (for example html) is no json
            simdjson::ondemand::json_type type = simdjson::ondemand::json_type::unknown;
            if (ec == simdjson::INCORRECT_TYPE && doc.type().get(type) == simdjson::SUCCESS && type != simdjson::ondemand::json_type::unknown) {
                return load_failed("invalid remote context");
            }
            return load_failed("loading remote context failed");
        }
        // the on-demand parser checks most of the json only when it reads it, and then throws
        // `simdjson_error`, which ends the whole document. So the whole document is checked here once.
        if (auto const ec = validate_json(doc_obj); ec != simdjson::SUCCESS) {
            return json_validation_result_to_error(ec, ParsingError::Type::RemoteContext, "loading remote context failed");
        }
        if (!doc.at_end()) {
            return load_failed("loading remote context failed");
        }
        return std::nullopt;
    }

    std::expected<Context, ContextParser::error_type> ContextParser::parse_local_context(simdjson::padded_string_view json, params::ParseContextParams p) {
        simdjson::ondemand::parser parser{};
        if (parser.allocate(json.size() * BufferSizeMult) != simdjson::SUCCESS) {
           return std::unexpected{make_error(ParsingError::Type::BadSyntax, "failed to allocate parser")};
        }
        simdjson::ondemand::document doc;
        if (parser.iterate(json).get(doc) != simdjson::SUCCESS) {
            return std::unexpected{make_error(ParsingError::Type::RemoteContext, "loading remote context failed")};
        }
        if (p.is_remote_context) {
            // remote contexts come from RemoteContextCache::resolve, which already checked the json
            auto ctx = doc.find_field(keyword_context);
            if (!ctx.has_value()) {
                return std::unexpected{make_error(ParsingError::Type::RemoteContext, "invalid remote context")};
            }
            return parse_context(*ctx, std::move(p));
        }
        if (doc.is_scalar()) {
            return std::unexpected{make_error(ParsingError::Type::BadSyntax, "context free floating scalar")};
        }
        return parse_context(doc, std::move(p));
    }
    std::expected<IRIMapping, ContextParser::error_type> ContextParser::iri_expansion(Context const &active_context,
                                                                                         std::optional<std::string_view> value,
                                                                                         bool document_relative,
                                                                                         bool vocab,
                                                                                         TermDefinition const *ignore_local,
                                                                                         params::ParseContextIRIExpansionParams *parse_ctx) {
        // https://www.w3.org/TR/json-ld11-api/#iri-expansion
        // 1
        if (!value.has_value()) {
            return IRIMapping{};
        }
        if (is_keyword(*value)) {
            return IRIMapping{std::string{*value}, IRIMappingType::Keyword};
        }
        // 2
        if (looks_like_keyword(*value)) {
            return IRIMapping{};
        }
        // 3
        if (parse_ctx != nullptr) {
            auto i = parse_ctx->active_context.try_find_term(*value);
            if (i != nullptr && i->parse_state != ParseState::Done && i != ignore_local) {
                auto e = parse_context_term({
                    .local_context = parse_ctx->local_context,
                    .local_context_merge = parse_ctx->local_context_merge,
                    .active_context = parse_ctx->active_context,
                    .term = *i,
                    .previous_terms = parse_ctx->previous_terms,
                    .base_iri = "",
                    .base_url = parse_ctx->base_url,
                    .remote_contexts = parse_ctx->remote_contexts,
                    .is_protected = parse_ctx->is_protected,
                    .override_protected = parse_ctx->override_protected,
                });
                if (e.has_value()) {
                    return std::unexpected(*e);
                }
            }
        }
        // 4
        auto *in_active = active_context.try_find_term(*value);
        if (in_active != nullptr && in_active->iri_mapping.type == IRIMappingType::Keyword && in_active != ignore_local) {
            return IRIMapping{in_active->iri_mapping.data, in_active->iri_mapping.type, std::string{*value}};
        }
        // 5
        if (vocab && in_active != nullptr && in_active != ignore_local) {
            return IRIMapping{in_active->iri_mapping.data, in_active->iri_mapping.type, std::string{*value}};
        }
        // 6
        {
            auto i = value->find(':');
            if (i != std::string_view::npos && i > 0) {
                auto pre = value->substr(0, i);
                auto post = value->substr(i + 1);
                if (pre == "_") {
                    if (keep_document_bnode_labels) {
                        return IRIMapping{std::string{post}, IRIMappingType::BlankNode};
                    }
                    return IRIMapping{std::format("{}{}", document_bnode_prefix, post), IRIMappingType::BlankNode};
                }
                if (post.starts_with("//")) {
                    return IRIMapping{std::string(*value), IRIMappingType::IRI};
                }
                if (parse_ctx != nullptr) {
                    auto term = parse_ctx->active_context.try_find_term(pre);
                    if (term != nullptr && term->parse_state != ParseState::Done) {
                        auto e = parse_context_term({
                            .local_context = parse_ctx->local_context,
                            .local_context_merge = parse_ctx->local_context_merge,
                            .active_context = parse_ctx->active_context,
                            .term = *term,
                            .previous_terms = parse_ctx->previous_terms,
                            .base_iri = "",
                            .base_url = parse_ctx->base_url,
                            .remote_contexts = parse_ctx->remote_contexts,
                            .is_protected = parse_ctx->is_protected,
                            .override_protected = parse_ctx->override_protected,
                        });
                        if (e.has_value()) {
                            return std::unexpected(*e);
                        }
                    }
                }
                auto term = active_context.try_find_term(pre);
                if (term != nullptr && term->iri_mapping.type != IRIMappingType::None && term->is_prefix) {
                    std::string v = term->iri_mapping.data;
                    v.append(post);
                    return IRIMapping{std::move(v), IRIMappingType::IRI, std::string{*value}};
                }

                try {
                    IRIView(*value).quick_validate();
                    return IRIMapping{std::string(*value), IRIMappingType::IRI};
                } catch (...) {
                    // ignore
                }
            }
        }
        // 7
        if (vocab && active_context.vocab.has_value()) {
            std::string v = *active_context.vocab;
            v.append(*value);
            return IRIMapping{std::move(v), IRIMappingType::IRI};
        }
        // 8
        if (document_relative) {
            if (active_context.base_iri.empty()) {
                return IRIMapping{std::string(""), IRIMappingType::None};
            }

            try {
                set_resolution_base(active_context.base_iri);
            } catch (InvalidIRI const &ii) {
                return std::unexpected(make_error(ParsingError::Type::BadIri, std::format("invalid base iri: {}", ii.what())));
            } catch (...) {
                return std::unexpected(make_error(ParsingError::Type::Internal, "unknown internal error"));
            }

            try {
                auto r = parse_state->iri_factory.from_maybe_relative_as_string(*value);
                return IRIMapping{std::string(r), IRIMappingType::IRI};
            } catch (InvalidIRI const &ii) {
                return std::unexpected(make_error(ParsingError::Type::BadIri, std::format("invalid relative iri: {}", ii.what())));
            } catch (...) {
                return std::unexpected(make_error(ParsingError::Type::Internal, "unknown internal error"));
            }
        }
        // 9
        // the value is no keyword, no blank node and no valid iri, so every check above failed.
        // the caller ignores an empty mapping.
        return IRIMapping{std::string(""), IRIMappingType::None};
    }
}  // namespace rdf4cpp::parser::json_ld
