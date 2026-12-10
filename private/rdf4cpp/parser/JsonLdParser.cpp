#include "JsonLdParser.hpp"
#include <uni_algo/case.h>

namespace rdf4cpp::parser {
    /**
     * Checks a language tag against the grammar the rdf serializations use:
     * one or more letters, followed by any number of parts of letters and digits, separated by '-'.
     * A tag outside of it cannot be written to n-triples or turtle.
     */
    static bool is_valid_language_tag(std::string_view tag) {
        static constexpr auto alpha = [](char const c) {
            return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        };
        static constexpr auto alpha_num = [](char const c) {
            return alpha(c) || (c >= '0' && c <= '9');
        };

        size_t i = 0;
        while (i < tag.size() && alpha(tag[i])) {
            ++i;
        }
        if (i == 0) {
            return false;
        }
        while (i < tag.size()) {
            if (tag[i] != '-') {
                return false;
            }
            ++i;
            size_t const part_start = i;
            while (i < tag.size() && alpha_num(tag[i])) {
                ++i;
            }
            if (i == part_start) {
                return false;
            }
        }
        return true;
    }
    std::expected<IStreamQuadIterator::ok_type, IStreamQuadIterator::error_type> IStreamQuadIterator::ImplJsonLd::fail(error_type error) {
        failed_ = true;
        return std::unexpected(std::move(error));
    }
    json_ld::IRIMapping IStreamQuadIterator::ImplJsonLd::make_new_bn() {
        return {
            std::format("{}{}", generated_bnode_prefix, blank_node_index_++),
            json_ld::IRIMappingType::BlankNode,
        };
    }
    std::expected<IRI, IStreamQuadIterator::error_type> IStreamQuadIterator::ImplJsonLd::make_iri(std::string_view iri) {
        try {
            return state_->iri_factory.create_and_validate(iri, state_->node_storage);
        } catch (InvalidIRI const &ii) {
            return std::unexpected(json_ld::make_error(ParsingError::Type::BadIri, ii.what()));
        } catch (...) {
            return std::unexpected(json_ld::make_error(ParsingError::Type::Internal, "unknown internal error"));
        }
    }
    std::expected<IRI, IStreamQuadIterator::error_type> IStreamQuadIterator::ImplJsonLd::make_iri(json_ld::IRIMapping const &iri) {
        if (iri.type != json_ld::IRIMappingType::IRI) {
            return std::unexpected(json_ld::make_error(ParsingError::Type::BadSyntax, "invalid type"));
        }
        return make_iri(iri.data);
    }
    std::expected<Node, IStreamQuadIterator::error_type> IStreamQuadIterator::ImplJsonLd::make_bn_or_iri(json_ld::IRIMapping const &mapping) {
        if (mapping.type == json_ld::IRIMappingType::BlankNode) {
            if (flags_.contains(ParsingFlag::NoParseBlankNode)) {
                return std::unexpected(json_ld::make_error(ParsingError::Type::BadSyntax,
                                                                   "Encountered blank node while parsing. hint: blank nodes are not allowed in the current document. note: json-ld also generates blank nodes for node objects without @id."));
            }
            try {
                if (state_->blank_node_scope_manager == nullptr || flags_.contains(ParsingFlag::KeepBlankNodeIds)) {
                    return BlankNode::make(mapping.data, state_->node_storage);
                }
                // one scope for the whole document, because json-ld blank node labels are shared
                // between the graphs of a document.
                return state_->blank_node_scope_manager.scope("").get_or_generate_node(mapping.data, state_->node_storage);
            } catch (InvalidNode const &e) {
                return std::unexpected(json_ld::make_error(ParsingError::Type::BadBlankNode, e.what()));
            } catch (...) {
                return std::unexpected(json_ld::make_error(ParsingError::Type::Internal, "unknown internal error"));
            }
        }

        return make_iri(mapping);
    }
    std::expected<json_ld::DirectionLiteralResult, IStreamQuadIterator::error_type> IStreamQuadIterator::ImplJsonLd::make_literal(json_ld::StringLikeLiteralMapping const &lit, json_ld::IRIMapping const &graph) {
        try {
            if (lit.language.has_value() && !is_valid_language_tag(*lit.language)) {
                return std::unexpected(json_ld::make_error(ParsingError::Type::BadLiteral, std::format("invalid language tag: {}", *lit.language)));
            }
            if (lit.direction != json_ld::BaseDirection::None) {
                std::string_view dir = lit.direction == json_ld::BaseDirection::Ltr ? "ltr" : "rtl";
                if (flags_.get_direction() == ParsingFlag::JsonLdDirectionI18n) {
                    auto lang = lit.language.has_value() ? static_cast<std::string_view>(*lit.language) : "";
                    auto dt = std::format("{}{}_{}", iri_i18n_prefix, una::cases::to_lowercase_utf8(lang), dir);
                    auto iri = make_iri(dt);
                    if (!iri.has_value()) {
                        return std::unexpected(iri.error());
                    }
                    return json_ld::DirectionLiteralResult{Literal::make_typed(lit.value, *iri, state_->node_storage)};
                }
                if (flags_.get_direction() == ParsingFlag::JsonLdDirectionCompound) {
                    auto bn = make_new_bn();
                    auto compound = make_bn_or_iri(bn);
                    if (!compound.has_value()) {
                        return std::unexpected(compound.error());
                    }
                    json_ld::DirectionLiteralResult r{*compound, std::array<Quad, 3>{}};
                    auto tmp = make_quad(graph, bn, json_ld::IRIMapping{std::string{iri_rdf_value}, json_ld::IRIMappingType::IRI}, Literal::make_simple(lit.value, state_->node_storage));
                    if (!tmp.has_value()) {
                        return std::unexpected(tmp.error());
                    }
                    r.extra_quads->at(0) = *tmp;
                    tmp = make_quad(graph, bn, json_ld::IRIMapping{std::string{iri_rdf_direction}, json_ld::IRIMappingType::IRI}, Literal::make_simple(dir, state_->node_storage));
                    if (!tmp.has_value()) {
                        return std::unexpected(tmp.error());
                    }
                    r.extra_quads->at(1) = *tmp;
                    if (lit.language.has_value()) {
                        tmp = make_quad(graph, bn, json_ld::IRIMapping{std::string{iri_rdf_language}, json_ld::IRIMappingType::IRI}, Literal::make_simple(una::cases::to_lowercase_utf8(*lit.language), state_->node_storage));
                        if (!tmp.has_value()) {
                            return std::unexpected(tmp.error());
                        }
                        r.extra_quads->at(2) = *tmp;
                    }
                    else {
                        r.extra_quads->at(2) = Quad{Node::make_null(), Node::make_null(), Node::make_null(), Node::make_null()};
                    }
                    return r;
                }
            }
            if (lit.language.has_value()) {
                return json_ld::DirectionLiteralResult{Literal::make_lang_tagged(lit.value, *lit.language, state_->node_storage)};
            }
            return json_ld::DirectionLiteralResult{Literal::make_simple(lit.value, state_->node_storage)};
        } catch (InvalidNode const &e) {
            return std::unexpected(json_ld::make_error(ParsingError::Type::BadLiteral, e.what()));
        } catch (...) {
            return std::unexpected(json_ld::make_error(ParsingError::Type::Internal, "unknown internal error"));
        }
    }
    std::expected<Literal, IStreamQuadIterator::error_type> IStreamQuadIterator::ImplJsonLd::make_literal(json_ld::TypedLiteralMapping const &lit) {
        try {
            auto dt = make_iri(lit.type);
            if (!dt.has_value()) {
                return std::unexpected(dt.error());
            }
            return Literal::make_typed(lit.value, *dt, state_->node_storage);
        } catch (InvalidNode const &e) {
            return std::unexpected(json_ld::make_error(ParsingError::Type::BadLiteral, e.what()));
        } catch (...) {
            return std::unexpected(json_ld::make_error(ParsingError::Type::Internal, "unknown internal error"));
        }
    }
    std::expected<IStreamQuadIterator::ok_type, IStreamQuadIterator::error_type> IStreamQuadIterator::ImplJsonLd::make_quad(json_ld::IRIMapping const &graph, json_ld::IRIMapping const &subject, json_ld::IRIMapping const &predicate, json_ld::IRIMapping const &object) {
        Node obj = Node::make_null();
        auto r = make_bn_or_iri(object);
        if (r.has_value()) {
            obj = *r;
        } else {
            return fail(r.error());
        }
        return make_quad(graph, subject, predicate, obj);
    }
    std::expected<IStreamQuadIterator::ok_type, IStreamQuadIterator::error_type> IStreamQuadIterator::ImplJsonLd::make_quad(json_ld::IRIMapping const &graph, json_ld::IRIMapping const &subject, json_ld::IRIMapping const &predicate, Node object) {
        Node gra = IRI::default_graph(state_->node_storage);
        Node sub = Node::make_null();
        IRI pred = IRI::make_null();

        if (graph.type != json_ld::IRIMappingType::None) {
            if (graph.type == json_ld::IRIMappingType::Keyword) {
                if (graph.data != keyword_default) {
                    return fail(json_ld::make_error(ParsingError::Type::BadSyntax, "found keyword as graph"));
                }
            } else {
                auto r = make_bn_or_iri(graph);
                if (r.has_value()) {
                    gra = *r;
                } else {
                    return fail(r.error());
                }
            }
        }
        {
            auto r = make_bn_or_iri(subject);
            if (r.has_value()) {
                sub = *r;
            } else {
                return fail(r.error());
            }
        }
        {
            if (predicate.type == json_ld::IRIMappingType::Keyword && predicate.data == keyword_type) {
                pred = IRI::rdf_type(state_->node_storage);
            } else {
                auto r = make_iri(predicate);
                if (r.has_value()) {
                    pred = *r;
                } else {
                    return fail(r.error());
                }
            }
        }

        return Quad{gra, sub, pred, object};
    }
    IStreamQuadIterator::ImplJsonLd::result_generator IStreamQuadIterator::ImplJsonLd::emit_literal(json_ld::IRIMapping const &graph,
                                                                                                   json_ld::IRIMapping const &subject,
                                                                                                   json_ld::IRIMapping const &predicate,
                                                                                                   json_ld::StringLikeLiteralMapping const &lit,
                                                                                                   params::ListObjOut *obj_out) {
        auto l = make_literal(lit, graph);
        if (!l.has_value()) {
            co_yield fail(l.error());
            co_return;
        }
        if (subject.type != json_ld::IRIMappingType::None && predicate.type != json_ld::IRIMappingType::None) {
            co_yield make_quad(graph, subject, predicate, l->object);
            if (failed_) {
                co_return;
            }
            if (l->extra_quads.has_value()) {
                co_yield std::ranges::elements_of(*l->extra_quads | std::views::filter([](Quad const &e) {
                    return !e.graph().null() && !e.subject().null() && !e.predicate().null() && !e.object().null();
                }));
            }
        }
        if (obj_out != nullptr) {
            *obj_out = l->object;
        }
    }
    IStreamQuadIterator::ImplJsonLd::result_generator IStreamQuadIterator::ImplJsonLd::emit_literal(json_ld::IRIMapping const &graph,
                                                                                                   json_ld::IRIMapping const &subject,
                                                                                                   json_ld::IRIMapping const &predicate,
                                                                                                   json_ld::TypedLiteralMapping const &lit,
                                                                                                   params::ListObjOut *obj_out) {
        auto l = make_literal(lit);
        if (!l.has_value()) {
            co_yield fail(l.error());
            co_return;
        }
        if (subject.type != json_ld::IRIMappingType::None && predicate.type != json_ld::IRIMappingType::None) {
            co_yield make_quad(graph, subject, predicate, *l);
            if (failed_) {
                co_return;
            }
        }
        if (obj_out != nullptr) {
            *obj_out = *l;
        }
    }
    IStreamQuadIterator::ImplJsonLd::result_generator IStreamQuadIterator::ImplJsonLd::parse(params::ParseParams p) {
        if (p.obj_out != nullptr) {
            *p.obj_out = std::monostate{};
        }

        // combines https://www.w3.org/TR/json-ld11-api/#node-map-generation and
        // https://www.w3.org/TR/json-ld11-api/#deserialize-json-ld-to-rdf-algorithm into one pass,
        // so the steps of those algorithms have no single counterpart here
        if (p.element.type() == simdjson::ondemand::json_type::array && !p.is_json_literal) {
            for (auto element : static_cast<simdjson::ondemand::array>(p.element)) {
                auto element_params = p;
                element_params.element = *element;
                co_yield std::ranges::elements_of(parse(element_params));
                if (failed_) {
                    co_return;
                }
            }
            co_return;
        }
        // simdjson on-demand reads only what is accessed, so the rest of a top level object needs to be iterated
        // for the iterator to reach the end of the document (checked with at_end).
        // a value can only be converted to an object while the iterator is at its start, so this happens before the expansion.
        std::optional<simdjson::ondemand::object> top_level_obj;
        if (p.is_top_level && p.element.type() == simdjson::ondemand::json_type::object) {
            top_level_obj = static_cast<simdjson::ondemand::object>(p.element);
        }
        auto expanded = expand_parser_.expand_level({
            .active_context = p.active_ctx,
            .active_property = p.active_property,
            .element = p.element,
            .base_iri = p.base_iri,
            .assume_no_scalar = p.is_top_level,
            .is_json_literal = p.is_json_literal,
            .element_obj = top_level_obj,
        });
        if (!expanded.has_value()) {
            co_yield fail(expanded.error());
            co_return;
        }
        co_yield std::ranges::elements_of(parse(p, *expanded));
        if (top_level_obj.has_value() && !failed_) {
            top_level_obj->reset();
            for (const auto _ : *top_level_obj) {
            }
        }
    }
    IStreamQuadIterator::ImplJsonLd::result_generator IStreamQuadIterator::ImplJsonLd::parse(params::ParseParams p, json_ld::ExpandedLevel &expanded) {
        if (std::holds_alternative<json_ld::Null>(expanded)) {
            if (p.is_included) {
                co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "invalid @included value"));
                co_return;
            }
            co_return;
        }

        if (std::holds_alternative<simdjson::ondemand::array>(expanded)) {
            auto ar = std::get<simdjson::ondemand::array>(expanded);
            ar.reset();
            for (auto element : ar) {
                auto element_params = p;
                element_params.element = *element;
                co_yield std::ranges::elements_of(parse(element_params));
                if (failed_) {
                    co_return;
                }
            }
            co_return;
        }

        if (std::holds_alternative<json_ld::ExpandedArray>(expanded)) {
            auto& ar = std::get<json_ld::ExpandedArray>(expanded);
            ar.array.reset();
            for (auto element : ar.array) {
                co_yield std::ranges::elements_of(parse({
                    .element = *element,
                    .active_ctx = ar.active_context == nullptr ? p.active_ctx : *ar.active_context,
                    .base_iri = p.base_iri,
                    .active_graph = p.active_graph,
                    .active_subject = p.active_subject,
                    .active_property = p.active_property,
                    .obj_out = p.obj_out,
                    .is_top_level = p.is_top_level,
                    .is_reverse = p.is_reverse,
                    .is_json_literal = p.is_json_literal,
                    .is_included = p.is_included,
                }));
                if (failed_) {
                    co_return;
                }
            }
            co_return;
        }

        // 4
        if (std::holds_alternative<json_ld::StringLikeLiteralMapping>(expanded)) {
            if (p.is_included) {
                co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "invalid @included value"));
                co_return;
            }
            if (p.is_reverse) {
                co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "invalid reverse property value"));
                co_return;
            }
            auto &literal_mapping = std::get<json_ld::StringLikeLiteralMapping>(expanded);
            co_yield std::ranges::elements_of(emit_literal(p.active_graph, p.active_subject, p.active_property, literal_mapping, p.obj_out));
            co_return;
        }
        if (std::holds_alternative<json_ld::TypedLiteralMapping>(expanded)) {
            if (p.is_included) {
                co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "invalid @included value"));
                co_return;
            }
            if (p.is_reverse) {
                co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "invalid reverse property value"));
                co_return;
            }
            auto &literal_mapping = std::get<json_ld::TypedLiteralMapping>(expanded);
            co_yield std::ranges::elements_of(emit_literal(p.active_graph, p.active_subject, p.active_property, literal_mapping, p.obj_out));
            co_return;
        }

        if (std::holds_alternative<json_ld::ExpandedMap>(expanded)) {
            auto &map = std::get<json_ld::ExpandedMap>(expanded);
            auto const &ctx = map.active_context == nullptr ? p.active_ctx : *map.active_context;

            simdjson::ondemand::object obj;
            if (!map.expanded_from_no_map) {
                obj = p.element;
                obj.reset();
            }

            // https://www.w3.org/TR/json-ld11/#named-graphs (default graph section)
            if (p.is_top_level && !map.expanded_from_no_map) {
                auto graph = map.try_find_keyword(keyword_graph);
                if (graph != nullptr) {
                    bool no_context = true;
                    for (auto const &entry : map.entries) {
                        static constexpr std::array gc = {keyword_graph, keyword_context};
                        if (entry.key.type != json_ld::IRIMappingType::Keyword || !std::ranges::any_of(gc, [&](std::string_view a) { return a == entry.key.data; })) {
                            no_context = false;
                            break;
                        }
                    }
                    if (no_context) {
                        auto [error_code, element] = try_get_field<simdjson::ondemand::value>(obj, graph->path);
                        if (error_code != simdjson::SUCCESS) {
                            co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "could not find graph value?"));
                        } else {
                            co_yield std::ranges::elements_of(parse({
                                .element = element,
                                .active_ctx = ctx,
                                .base_iri = p.base_iri,
                                .active_graph = p.active_graph,
                                .active_subject = p.active_subject,
                                .active_property = p.active_property,
                                .is_reverse = p.is_reverse,
                            }));
                        }
                        co_return;
                    }
                }
            }

            if (!map.expanded_from_no_map) {  // 5
                auto list = map.try_find_keyword(keyword_list);
                if (list != nullptr) {
                    if (p.is_reverse) {
                        co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "invalid reverse property value"));
                        co_return;
                    }
                    auto [error_code, list_array] = try_get_field<simdjson::ondemand::value>(obj, list->path);
                    if (error_code != simdjson::SUCCESS) {
                        co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "could not find list value?"));
                    } else {
                        co_yield std::ranges::elements_of(parse_list({
                            .ar = list_array,
                            .active_ctx = ctx,
                            .base_iri = p.base_iri,
                            .active_graph = p.active_graph,
                            .active_subject = p.active_subject,
                            .active_property = p.active_property,
                            .obj_out = p.obj_out,
                            .recursive_list = false,
                        }));
                    }
                    co_return;
                }
            }

            // 6
            {
                json_ld::IRIMapping id{};
                auto id_entry = map.try_find_keyword(keyword_id);
                if (id_entry != nullptr && !id_entry->keyword_values.empty()) {
                    id = std::move(id_entry->keyword_values[0]);  // NOLINT(*-pro-bounds-avoid-unchecked-container-access)
                    if (id.type == json_ld::IRIMappingType::None) {
                        // the node object is dropped, so its entries are never read and simdjson on-demand never checks them
                        if (!map.expanded_from_no_map) {
                            struct PathSetEntry {
                                json_ld::KeyPath const *path;

                                auto operator<=>(const PathSetEntry &o) const noexcept {
                                    return *path <=> *o.path;
                                }
                            };
                            std::set<PathSetEntry> checked_paths;
                            for (auto const &entry : map.entries) {
                                // an entry without a path holds values that expand_level already read
                                if (entry.path.keys.empty() || !checked_paths.emplace(&entry.path).second) {
                                    continue;
                                }
                                auto [ec, v] = try_get_field<simdjson::ondemand::value>(obj, entry.path);
                                if (ec == simdjson::SUCCESS) {
                                    ec = expand_parser_.context_parser.validate_json(v);
                                }
                                auto err = json_ld::ContextParser::json_validation_result_to_error(ec, ParsingError::Type::BadSyntax, "invalid node object (broken json):");
                                if (err.has_value()) {
                                    co_yield fail(std::move(*err));
                                    co_return;
                                }
                            }
                        }
                        co_return;
                    }
                }
                if (id.type == json_ld::IRIMappingType::None) {
                    id = make_new_bn();
                }
                if (p.active_subject.type != json_ld::IRIMappingType::None && p.active_property.type != json_ld::IRIMappingType::None) {
                    if (p.is_reverse) {
                        co_yield make_quad(p.active_graph, id, p.active_property, p.active_subject);
                    } else {
                        co_yield make_quad(p.active_graph, p.active_subject, p.active_property, id);
                    }
                    if (failed_) {
                        co_return;
                    }
                }

                {
                    for (auto const &type_entry : map.entries) {
                        if (type_entry.key.is_keyword(keyword_type)) {
                            for (auto const &keyword : type_entry.keyword_values) {
                                if (keyword.type != json_ld::IRIMappingType::None) {
                                    co_yield make_quad(p.active_graph, id, type_entry.key, keyword);
                                    if (failed_) {
                                        co_return;
                                    }
                                }
                            }
                        }
                    }
                }

                if (!map.expanded_from_no_map) {
                    auto graph_entry = map.try_find_keyword(keyword_graph);
                    if (graph_entry != nullptr) {
                        auto [error_code, element] = try_get_field<simdjson::ondemand::value>(obj, graph_entry->path);
                        if (error_code != simdjson::SUCCESS) {
                            co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "could not find graph value?"));
                            co_return;
                        }
                        auto const *context = graph_entry->active_context;
                        if (context == nullptr) {
                            context = &ctx;
                        }
                        co_yield std::ranges::elements_of(parse({
                            .element = element,
                            .active_ctx = *context,
                            .base_iri = p.base_iri,
                            .active_graph = id,
                            .active_subject = {},
                            .active_property = {},
                        }));
                        if (failed_) {
                            co_return;
                        }
                    }
                }

                for (auto &entry : map.entries) {
                    if (entry.key.is_keyword(keyword_included)) {
                        if (map.expanded_from_no_map) {
                            continue;
                        }
                        auto [error_code, element] = try_get_field<simdjson::ondemand::value>(obj, entry.path);
                        if (error_code != simdjson::SUCCESS) {
                            co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "could not find included value?"));
                        } else {
                            auto const *context = entry.active_context;
                            if (context == nullptr) {
                                context = &ctx;
                            }
                            co_yield std::ranges::elements_of(parse({
                                .element = element,
                                .active_ctx = *context,
                                .base_iri = p.base_iri,
                                .active_graph = p.active_graph,
                                .active_subject = {},
                                .active_property = {},
                                .is_json_literal = entry.is_json_literal,
                                .is_included = true,
                            }));
                        }
                        if (failed_) {
                            co_return;
                        }
                    } else if (entry.key.type != json_ld::IRIMappingType::Keyword) {
                        auto const *context = entry.active_context;
                        if (context == nullptr) {
                            context = &ctx;
                        }
                        if (entry.pre_expanded_value.has_value()) {
                            auto &val = *entry.pre_expanded_value;
                            if (std::holds_alternative<json_ld::StringLikeLiteralMapping>(val)) {
                                auto &literal_mapping = std::get<json_ld::StringLikeLiteralMapping>(val);
                                co_yield std::ranges::elements_of(emit_literal(p.active_graph, id, entry.key, literal_mapping, nullptr));
                            } else if (std::holds_alternative<json_ld::TypedLiteralMapping>(val)) {
                                auto &literal_mapping = std::get<json_ld::TypedLiteralMapping>(val);
                                co_yield std::ranges::elements_of(emit_literal(p.active_graph, id, entry.key, literal_mapping, nullptr));
                            } else if (std::holds_alternative<json_ld::IRIMapping>(val)) {
                                auto &iri = std::get<json_ld::IRIMapping>(val);
                                if (id.type != json_ld::IRIMappingType::None && entry.key.type != json_ld::IRIMappingType::None) {
                                    if (p.is_reverse) {
                                        co_yield make_quad(p.active_graph, iri, entry.key, id);
                                    } else {
                                        co_yield make_quad(p.active_graph, id, entry.key, iri);
                                    }
                                }
                            }
                            if (failed_) {
                                co_return;
                            }
                            continue;
                        }
                        if (map.expanded_from_no_map) {
                            continue;
                        }
                        if (entry.as_list) {
                            if (p.is_reverse) {
                                co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "invalid reverse property value"));
                                co_return;
                            }
                            auto [error_code, list_value] = try_get_field<simdjson::ondemand::value>(obj, entry.path);
                            if (error_code != simdjson::SUCCESS) {
                                co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "could not find property value?"));
                            } else {
                                co_yield std::ranges::elements_of(parse_list({
                                    .ar = list_value,
                                    .active_ctx = *context,
                                    .base_iri = p.base_iri,
                                    .active_graph = p.active_graph,
                                    .active_subject = id,
                                    .active_property = entry.key,
                                    .obj_out = p.obj_out,
                                    .recursive_list = true,
                                }));
                            }
                            if (failed_) {
                                co_return;
                            }
                            continue;
                        }
                        auto [error_code, value] = try_get_field<simdjson::ondemand::value>(obj, entry.path);
                        if (error_code != simdjson::SUCCESS) {
                            co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "could not find property value?"));
                        } else {
                            if (entry.as_multiple_graphs) {
                                simdjson::ondemand::array array;
                                if (value.get(array) != simdjson::SUCCESS) {
                                    co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "multigraph not array?"));
                                    co_return;
                                }
                                for (auto array_entry : array) {
                                    auto graph = make_new_bn();
                                    if (id.type != json_ld::IRIMappingType::None && entry.key.type != json_ld::IRIMappingType::None) {
                                        if (p.is_reverse) {
                                            co_yield make_quad(p.active_graph, graph, entry.key, id);
                                        } else {
                                            co_yield make_quad(p.active_graph, id, entry.key, graph);
                                        }
                                        if (failed_) {
                                            co_return;
                                        }
                                    }
                                    co_yield std::ranges::elements_of(parse({
                                        .element = *array_entry,
                                        .active_ctx = *context,
                                        .base_iri = p.base_iri,
                                        .active_graph = graph,
                                        .active_subject = {},
                                        .active_property = {},
                                        .is_json_literal = entry.is_json_literal,
                                    }));
                                    if (failed_) {
                                        co_return;
                                    }
                                }
                            } else if (entry.as_graph) {
                                auto graph = make_new_bn();
                                if (id.type != json_ld::IRIMappingType::None && entry.key.type != json_ld::IRIMappingType::None) {
                                    if (p.is_reverse) {
                                        co_yield make_quad(p.active_graph, graph, entry.key, id);
                                    } else {
                                        co_yield make_quad(p.active_graph, id, entry.key, graph);
                                    }
                                    if (failed_) {
                                        co_return;
                                    }
                                }
                                co_yield std::ranges::elements_of(parse({
                                    .element = value,
                                    .active_ctx = *context,
                                    .base_iri = p.base_iri,
                                    .active_graph = graph,
                                    .active_subject = {},
                                    .active_property = {},
                                    .is_json_literal = entry.is_json_literal,
                                }));
                            } else if (entry.language_map.has_value()) {
                                if (value.type() != simdjson::ondemand::json_type::object) {
                                    co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "not a map?"));
                                    co_return;
                                }
                                for (auto language_to_str : simdjson::ondemand::object{value}) {
                                    std::string_view const lang = language_to_str.unescaped_key();
                                    for (auto str : json_ld::ValueArrayIter{*language_to_str.value()}) {
                                        std::string_view string;
                                        if (str.get(string) != simdjson::SUCCESS) {
                                            co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "invalid language map value"));
                                            co_return;
                                        }
                                        auto expanded_lang = expand_parser_.context_parser.iri_expansion(*context, lang, false, true);
                                        auto lit = expanded_lang.has_value() && expanded_lang->is_keyword(keyword_none) ? Literal::make_simple(string) : Literal::make_lang_tagged(string, lang);
                                        co_yield make_quad(p.active_graph, id, entry.key, lit);
                                        if (failed_) {
                                            co_return;
                                        }
                                    }
                                }
                            } else {
                                params::ParseParams const pa{
                                    .element = value,
                                    .active_ctx = *context,
                                    .base_iri = p.base_iri,
                                    .active_graph = p.active_graph,
                                    .active_subject = id,
                                    .active_property = entry.key,
                                    .is_reverse = entry.is_reverse,
                                    .is_json_literal = entry.is_json_literal,
                                };
                                if (entry.next_level_pre_expanded.has_value()) {
                                    co_yield std::ranges::elements_of(parse(pa, *entry.next_level_pre_expanded));
                                } else {
                                    co_yield std::ranges::elements_of(parse(pa));
                                }
                            }
                        }
                        if (failed_) {
                            co_return;
                        }
                    }
                }

                if (p.obj_out != nullptr) {
                    *p.obj_out = std::move(id);
                }
            }
        }

        co_return;
    }
    IStreamQuadIterator::ImplJsonLd::result_generator IStreamQuadIterator::ImplJsonLd::parse_list(params::ParseListParams p) {
        json_ld::IRIMapping current_bn{};
        json_ld::IRIMapping const first{std::string{list_iris::iri_first}, json_ld::IRIMappingType::IRI};
        json_ld::IRIMapping const rest{std::string{list_iris::iri_rest}, json_ld::IRIMappingType::IRI};
        json_ld::IRIMapping const nil{std::string{list_iris::iri_nil}, json_ld::IRIMappingType::IRI};
        json_ld::IRIMapping const *curr_sub = &p.active_subject;
        json_ld::IRIMapping const *curr_pred = &p.active_property;
        for (auto list_elem : json_ld::ValueArrayIter{p.ar}) {
            params::ListObjOut curr_obj{};
            {
                if (p.recursive_list && *list_elem.type() == simdjson::ondemand::json_type::array) {
                    co_yield std::ranges::elements_of(parse_list({
                        .ar = list_elem,
                        .active_ctx = p.active_ctx,
                        .base_iri = p.base_iri,
                        .active_graph = p.active_graph,
                        .active_subject = {},
                        .active_property = p.active_property,
                        .obj_out = &curr_obj,
                        .recursive_list = true,
                    }));
                } else {
                    co_yield std::ranges::elements_of(parse({
                        .element = list_elem,
                        .active_ctx = p.active_ctx,
                        .base_iri = p.base_iri,
                        .active_graph = p.active_graph,
                        .active_subject = {},
                        .active_property = p.active_property,
                        .obj_out = &curr_obj,
                    }));
                }
            }
            if (failed_) {
                co_return;
            }
            if (std::holds_alternative<std::monostate>(curr_obj)) {
                continue;
            }
            auto next_bn = make_new_bn();
            if (p.obj_out != nullptr) {
                *p.obj_out = next_bn;
                p.obj_out = nullptr;
            }
            if (curr_sub->type != json_ld::IRIMappingType::None && curr_pred->type != json_ld::IRIMappingType::None) {
                co_yield make_quad(p.active_graph, *curr_sub, *curr_pred, next_bn);
                if (failed_) {
                    co_return;
                }
            }
            if (std::holds_alternative<json_ld::IRIMapping>(curr_obj)) {
                co_yield make_quad(p.active_graph, next_bn, first, std::get<json_ld::IRIMapping>(curr_obj));
            } else if (std::holds_alternative<Node>(curr_obj)) {
                co_yield make_quad(p.active_graph, next_bn, first, std::get<Node>(curr_obj));
            }
            if (failed_) {
                co_return;
            }
            current_bn = std::move(next_bn);
            curr_sub = &current_bn;
            curr_pred = &rest;
        }
        if (p.obj_out != nullptr) {
            *p.obj_out = nil;
            p.obj_out = nullptr;
        }
        if (curr_sub->type != json_ld::IRIMappingType::None && curr_pred->type != json_ld::IRIMappingType::None) {
            co_yield make_quad(p.active_graph, *curr_sub, *curr_pred, nil);
        }
    }
    IStreamQuadIterator::ImplJsonLd::result_generator IStreamQuadIterator::ImplJsonLd::parse() {
        // simdjson and the node implementation report by exception, the iterator reports by error quad.
        // an error ends the parse, because simdjson cannot resume after a broken token.
        std::optional<error_type> error;
        if (!json_data_.has_value()) {
            co_yield fail(json_data_.error());
            co_return;
        }
        try {
            simdjson::ondemand::parser parser{};
            auto c = parser.allocate(json_data_->size() * json_ld::ContextParser::BufferSizeMult);
            if (c != simdjson::SUCCESS) {
                co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "failed to allocate parser"));
                co_return;
            }
            simdjson::ondemand::document doc = parser.iterate(simdjson::pad(*json_data_));
            if (doc.is_scalar()) {
                co_yield fail(json_ld::make_error(ParsingError::Type::BadSyntax, "free floating scalar"));
                co_return;
            }
            json_ld::Context ctx{};
            ctx.base_iri = state_->iri_factory.get_base();
            co_yield std::ranges::elements_of(parse({
                .element = doc,
                .active_ctx = ctx,
                .base_iri = ctx.base_iri,
                .active_graph = {std::string{keyword_default}, json_ld::IRIMappingType::Keyword},
                .active_subject = {},
                .active_property = {},
                .is_top_level = true,
            }));
            // an earlier error ends the parse early, so the document is not at its end
            if (!failed_ && !doc.at_end()) {
                error = json_ld::make_error(ParsingError::Type::BadSyntax, "parser not at the end");
            }
        } catch (simdjson::simdjson_error const &e) {
            error = json_ld::make_error(ParsingError::Type::BadSyntax, e.what());
        } catch (InvalidNode const &e) {
            error = json_ld::make_error(ParsingError::Type::BadLiteral, e.what());
        }
        if (error.has_value()) {
            co_yield fail(std::move(*error));
        }
    }
    std::optional<std::expected<IStreamQuadIterator::ok_type, IStreamQuadIterator::error_type>> IStreamQuadIterator::ImplJsonLd::next() {
        if (current_iter_ == std::default_sentinel) {
            return std::nullopt;
        }
        expand_parser_.context_parser.stack_limiter.re_init();
        auto r = *current_iter_;
        ++current_iter_;
        return r;
    }
    uint64_t IStreamQuadIterator::ImplJsonLd::current_line() const noexcept {
        return 0;
    }
    uint64_t IStreamQuadIterator::ImplJsonLd::current_column() const noexcept {
        return 0;
    }
    IStreamQuadIterator::ImplJsonLd::ImplJsonLd(std::expected<std::string, error_type> json, ParsingFlags flags, state_type *initial_state)
        : owned_state_(initial_state == nullptr ? std::make_unique<state_type>() : nullptr),
          state_(initial_state == nullptr ? owned_state_.get() : initial_state),
          json_data_(std::move(json)),
          expand_parser_(state_, std::string(state_->iri_factory.get_base()), flags.contains(ParsingFlag::KeepBlankNodeIds), state_->stack_space_limit),
          flags_(flags),
          active_generator_(parse()),
          current_iter_(active_generator_.begin()) {
    }
    IStreamQuadIterator::ImplJsonLd::ImplJsonLd(void *stream, ReadFunc read, ErrorFunc error, EOFFunc, ParsingFlags flags, state_type *initial_state)
        : ImplJsonLd([&]() -> std::expected<std::string, error_type> {
              // a read of 0 means nothing more to read, like fread: eof or error
              std::string buff{};
              size_t n;
              do {
                  auto i = buff.size();
                  buff.append(StreamChunkSize, '\0');
                  n = read(&buff[i], 1, StreamChunkSize, stream);  // NOLINT(*-pro-bounds-avoid-unchecked-container-access)
                  buff.resize(i + n);
              } while (n != 0);
            
              if (error(stream) != 0) {
                  return std::unexpected{json_ld::make_error(ParsingError::Type::Io, "reading the input failed")};
              }
              return buff;
          }(),
                     flags, initial_state) {
    }
}  // namespace rdf4cpp::parser