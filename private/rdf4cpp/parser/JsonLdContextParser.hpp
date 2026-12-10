#ifndef RDF4CPP_JSONLDCONTEXTPARSER_HPP
#define RDF4CPP_JSONLDCONTEXTPARSER_HPP

#include <rdf4cpp/IRIFactory.hpp>
#include <rdf4cpp/parser/IStreamQuadIterator.hpp>

#include <rdf4cpp/parser/JsonLdParserTypes.hpp>

#include <expected>
#include <vector>
#include <map>

#include <simdjson.h>

namespace rdf4cpp::parser {
    namespace params {
        struct ParseContextParams {
            json_ld::Context const &active_context; // NOLINT(*-avoid-const-or-ref-data-members)
            std::string_view base_iri;
            std::string_view base_url;
            std::vector<std::string> remote_contexts;
            bool override_protected = false;
            bool propagate = true;
            bool validate_scoped_contexts = true;
            bool is_remote_context = false;
            size_t &number_of_remote_contexts; // NOLINT(*-avoid-const-or-ref-data-members)
        };
        struct ParseContextTermParams {
            simdjson::ondemand::object local_context;
            std::optional<simdjson::ondemand::object> local_context_merge;
            json_ld::Context &active_context;                            // NOLINT(*-avoid-const-or-ref-data-members)
            json_ld::TermDefinition &term;                               // NOLINT(*-avoid-const-or-ref-data-members)
            std::vector<json_ld::TermDefinition> const &previous_terms;  // NOLINT(*-avoid-const-or-ref-data-members)
            std::string_view base_iri;
            std::string_view base_url;
            std::vector<std::string> remote_contexts;
            bool is_protected = false;
            bool override_protected = false;
        };
        struct ParseContextIRIExpansionParams {
            json_ld::Context &active_context;  // NOLINT(*-avoid-const-or-ref-data-members)
            simdjson::ondemand::object local_context;
            std::optional<simdjson::ondemand::object> local_context_merge;
            std::vector<json_ld::TermDefinition> const &previous_terms;  // NOLINT(*-avoid-const-or-ref-data-members)
            std::string_view base_url;
            std::vector<std::string> remote_contexts;
            bool is_protected;
            bool override_protected;
        };
    }  // namespace params

    namespace json_ld {
        struct ContextParser;

        struct RemoteContextCache {
            std::map<std::string, RemoteContextEntry, std::less<>> contexts;

            struct ResolveResult {
                simdjson::padded_string_view data;
                std::string_view final_url;
            };

            /**
             * Loads url (or returns it from the cache) and checks that it is valid json with an object at the top level.
             * Only documents that passed the check are cached, so the check runs once per document.
             */
            std::expected<ResolveResult, ParsingError> resolve(std::string_view url, ContextParser &parser);
        };

        struct ContextParser {
            using error_type = ParsingError;
            /**
             * A base set by the document stays in the state after parsing, like in the other parsers.
             */
            IStreamQuadIterator::state_type* parse_state;
            std::string original_base_iri;
            RemoteContextCache remote_context_cache;
            /**
             * If set, blank node labels of the document are used as they are. Otherwise they get
             * document_bnode_prefix, which keeps them apart from the labels the parser generates.
             */
            bool keep_document_bnode_labels;
            // moving the contained objects is not allowed
            std::forward_list<Context> context_storage;
            StackSpaceLimiter stack_limiter;

            inline explicit ContextParser(std::string base_iri, bool const keep_document_bnode_labels, IStreamQuadIterator::state_type *parse_state, size_t stack_limit)
                : parse_state(parse_state),
                  original_base_iri(std::move(base_iri)),
                  keep_document_bnode_labels(keep_document_bnode_labels),
                  stack_limiter(stack_limit) {
            }

            /**
             * Sets the base of parse_state->iri_factory, skipping the validation if it is already set to base.
             */
            void set_resolution_base(std::string_view base);

            std::expected<Context, error_type> parse_context(simdjson::ondemand::value local_context, params::ParseContextParams p);
            std::optional<error_type> parse_context_term(params::ParseContextTermParams p);

            std::expected<Context, error_type> parse_local_context(simdjson::padded_string_view json, params::ParseContextParams p);

            /**
             * Checks that `token` is a json number: -?(0|[1-9][0-9]*)(\.[0-9]+)?([eE][+-]?[0-9]+)?
             * The check ignores the json whitespace that raw_json_token appends to `token`.
             */
            static bool is_json_number(std::string_view token);
            /**
             * Iterates over all arrays, objects and strings in `value`, so that simdjson checks their syntax.
             * Numbers are not parsed.
             * The depth is only limited by stack_limiter. In debug builds (SIMDJSON_DEVELOPMENT_CHECKS), simdjson asserts
             * when it opens an object or array at simdjson::DEFAULT_MAX_DEPTH or deeper; that is not checked here.
             */
            simdjson::error_code validate_json(simdjson::ondemand::value value);
            /**
             * Iterates over all members of `obj`, see the overload above. The document of `obj` has to be rewound before reading it again.
             */
            simdjson::error_code validate_json(simdjson::ondemand::object &obj);
            /**
             * Iterates over all entries of `arr`, see the overload above. The document of `arr` has to be rewound before reading it again.
             */
            simdjson::error_code validate_json(simdjson::ondemand::array &arr);
            /**
             * Checks that `json` is a single object, see the overloads above.
             * Returns an error iff the check failed.
             */
            std::optional<ParsingError> validate_json(simdjson::padded_string_view json);


            std::expected<IRIMapping, error_type> iri_expansion(Context const &active_context,
                                                                   std::optional<std::string_view> value,
                                                                   bool document_relative,
                                                                   bool vocab,
                                                                   TermDefinition const *ignore_local = nullptr,
                                                                   params::ParseContextIRIExpansionParams *parse_ctx = nullptr);

            /**
             * Converts the result `ec` of validate_json to an error.
             * DEPTH_ERROR becomes a stack limit error, any other failure an error of `type` with `message`, followed by the simdjson error message.
             * Returns std::nullopt iff `ec` is SUCCESS.
             */
            static std::optional<error_type> json_validation_result_to_error(simdjson::error_code ec, ParsingError::Type type = ParsingError::Type::BadSyntax, std::string_view message = "invalid term definition (broken json):");

            /**
             * Factor between the document size and the simdjson parser capacity.
             * simdjson keeps one string buffer per document and advances it on every get_string and
             * unescaped_key, without ever reusing the space. This parser reads the same fields again in
             * every pass over an object, so the buffer has to hold the strings of the document several
             * times over. Exceeding it writes past the buffer, the check for that is only compiled in
             * with SIMDJSON_DEVELOPMENT_CHECKS.
             */
            static constexpr size_t BufferSizeMult = 5;

        private:
            /**
             * Iterates `ob` to its end and checks the json of all of its values with validate_json.
             * The iterator is shared with a term definition that is currently processed
             * and needs the one in `ob`, so leaving a term definition early must still do this.
             * Returns an error iff the check failed.
             */
            std::optional<error_type> finish_object(simdjson::ondemand::object &ob);
        };
    }  // namespace json_ld
}  // namespace rdf4cpp::parser

#endif  //RDF4CPP_JSONLDCONTEXTPARSER_HPP
