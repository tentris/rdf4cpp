#ifndef RDF4CPP_RDF_PARSER_PARSINGSTATE_HPP
#define RDF4CPP_RDF_PARSER_PARSINGSTATE_HPP

#include <rdf4cpp/IRIFactory.hpp>
#include <rdf4cpp/bnode_mngt/reference_backends/scope_manager/MergeNodeScopeManager.hpp>
#include <rdf4cpp/bnode_mngt/reference_backends/scope_manager/UnionNodeScopeManager.hpp>
#include <rdf4cpp/storage/NodeStorage.hpp>

namespace rdf4cpp::parser {

/**
 * The publicly known internal state of the IStreamQuadIterator.
 * Values of this type can be used to specify the initial state of IStreamQuadIterators, and
 * therefore states can be reused between different instantiations.
 *
 * @example
 * @code
 * IStreamQuadIterator::state_type state{};
 * {
 *     std::ifstream ifs_1{"some_file.txt"};
 *     IStreamQuadIterator qit_1{ifs_1, ParsingFlags::none(), &state};
 *     // consume qit_1 ...
 * }
 *
 * {
 *     std::ifstream ifs_2{"some_other_file.txt"};
 *     IStreamQuadIterator qit_2{ifs_2, ParsingFlags::none(), &state};
 *     // consume qit_2 with state inherited from qit_1 ...
 * }
 * @endcode
 */
struct ParsingState {
    /**
     * The initial prefixes the parser has knowledge of
     * @note default value is an empty map
     * @note the parser writes the prefixes and the base of the document into it, so a reused state keeps them.
     * @note after a JSON-LD parse, the base can be the url of a remote context that contains a relative url.
     */
    IRIFactory iri_factory{};

    /**
     * The node storage to put the parsed quads into
     */
    storage::DynNodeStoragePtr node_storage = storage::default_node_storage;

    /**
     * The node scope manager to use while parsing files
     * the scopes names passed in are the graph identifiers.
     *
     * By default no scope is used, this means all blank nodes will keep the labels from the file.
     */
    bnode_mngt::DynNodeScopeManagerPtr blank_node_scope_manager = nullptr;

    /**
     * A function that is called for each node that is parsed.
     * To discard a triple throw an exception from this function.
     */
    std::function<void(Node const &)> inspect_node_func = []([[maybe_unused]] Node const &n) { /* noop */ };

    /// The response contained json-ld
    struct JsonLdData {
        std::string data; ///< json-ld data
    };

    /// The response contained something other than json-ld
    struct OtherData {
        std::vector<std::string> link_headers; ///< contents of the HTTP link headers of the response
    };

    /**
     * The result of a successful request_url call.
     * data is the body of the requested document (JsonLdData). For a response that is no json-ld, it holds
     * the HTTP Link headers instead (OtherData), the parser then follows a link with rel=alternate and type=application/ld+json.
     * final_url is the url of the document after the redirects (documentUrl in the JSON-LD API).
     * final_url is expected to be absolute (there might have been a in-between redirect which changed the hostname, which our parser would not know about).
     * For a remote context, relative context urls inside the document resolve against it.
     * If the request was not redirected, it can stay empty, then the requested url is used.
     * For `@import` it is not used: relative urls in the imported context resolve against
     * the same base url as the context that contains the `@import`.
     */
    struct RequestResult {
        std::variant<JsonLdData, OtherData> data;
        std::string final_url;
    };

    using RequestUrlResult = std::expected<RequestResult, std::string>;
    using RequestUrlFunc = std::function<RequestUrlResult(std::string_view)>;

    /**
     * A function that is called for each URL requested by a parser (currently only JSON_LD remote context & import).
     * The function should return the result of querying that URL or an error message.
     * The passed URL is already absolute and no pre-parsing of the servers data is necessary
     * (like stripping the top level object and only passing its context member).
     * The passed URL is only valid during the call, copy it if you want to keep it longer.
     * Results are cached only per IStreamQuadIterator.
     * Default behavior is to always return an error.
     */
    RequestUrlFunc request_url = [](std::string_view) {
        return std::unexpected{"remote context not supported"};
    };

    /// default value for remote_context_size_limit
    static constexpr size_t default_remote_context_size_limit = 100;

    /**
     * Limit of the JSON-LD parser on remote contexts.
     * The parser counts the remote contexts that it processes for one `@context` of the document,
     * or for one scoped context that the expansion applies. Each of them starts again at 0.
     * Every remote context that is processed counts. This includes the remote contexts that other remote
     * contexts name, and the remote contexts in the scoped contexts of new terms, which are checked at the end.
     * A remote context counts each time it is processed, also when it comes from the cache and is not requested again.
     * `@import` does not count.
     * If the count is larger than `remote_context_size_limit` when the next remote context is processed,
     * the parser reports "context overflow" (ParsingError::Type::LimitExceeded). So up to `remote_context_size_limit + 1` remote contexts are processed,
     * and with 0 one remote context is still processed. The default is 100.
     */
    size_t remote_context_size_limit = default_remote_context_size_limit;

    /// default value for stack_space_limit
    static constexpr size_t default_stack_space_limit = 1024uz * 1024uz;

    /**
     * Limit the JSON-LD parser on stack space.
     * Depending on how the thread running the parser is configured, different limits are required.
     * Example: a std::thread on macOS has only 512KiB, so the limit should be lowered from the default.
     * A reached limit is reported as "stack limit" (ParsingError::Type::LimitExceeded).
     * In debug builds (simdjson defines SIMDJSON_DEVELOPMENT_CHECKS if NDEBUG is not defined and the build is not optimized), simdjson additionally aborts with an assert when objects and arrays
     * are nested simdjson::DEFAULT_MAX_DEPTH (1024) levels deep or deeper, independent of this limit.
     */
    size_t stack_space_limit = default_stack_space_limit;
};

}  //namespace rdf4cpp::parser

#endif  //RDF4CPP_RDF_PARSER_PARSINGSTATE_HPP
