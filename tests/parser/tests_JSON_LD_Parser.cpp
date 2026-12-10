#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <rdf4cpp.hpp>

#include "parser_test_helpers.hpp"

#include <thread>

#include <simdjson.h>

using namespace rdf4cpp;
using namespace rdf4cpp::parser;

std::string remote_test_file_to_str(std::string_view file_name) {
    return parse_test_helpers::parser_test_remote_test_file_to_str(file_name, JSON_LD_STREAMING_TEST_DATA_DIR / "tests/stream-toRdf");
}

std::expected<ParsingState::RequestResult, std::string> resolve_test_url(std::string_view url) {
    static constexpr std::string_view pre = "https://w3c.github.io/json-ld-streaming/tests/";
    if (url.starts_with(pre)) {
        auto path = url;
        path.remove_prefix(pre.size());
        return ParsingState::RequestResult{ParsingState::JsonLdData{remote_test_file_to_str(path)}, std::string{url}};
    }
    return std::unexpected{std::format("unexpected url {}", url)};
}

void jsonld_test_positive(std::string json_str, std::string nt_str, std::string_view base_iri, bool dedup = false, ParsingFlag dir = ParsingFlag::JsonLdDirectionNone) {
    parse_test_helpers::parser_test_positive(std::move(json_str), std::move(nt_str), base_iri, ParsingFlag::JsonLd | dir, ParsingFlag::NQuads, &resolve_test_url, dedup);
}

void jsonld_test_negative(std::string json_str, std::string_view base_iri) {
    parse_test_helpers::parser_test_negative(std::move(json_str), base_iri, &resolve_test_url, ParsingFlag::JsonLd);
}

void jsonld_test_negative_flags(std::string json_str, std::string_view base_iri, ParsingFlags flags) {
    parse_test_helpers::parser_test_negative(std::move(json_str), base_iri, &resolve_test_url, flags);
}

TEST_CASE("test cases from json-ld-streaming") {
    // positive tests
    jsonld_test_positive(remote_test_file_to_str("0001-in.jsonld"), remote_test_file_to_str("0001-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0001");
    jsonld_test_positive(remote_test_file_to_str("0002-in.jsonld"), remote_test_file_to_str("0002-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0002");
    jsonld_test_positive(remote_test_file_to_str("0003-in.jsonld"), remote_test_file_to_str("0003-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0003");
    jsonld_test_positive(remote_test_file_to_str("0004-in.jsonld"), remote_test_file_to_str("0004-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0004");
    jsonld_test_positive(remote_test_file_to_str("0005-in.jsonld"), remote_test_file_to_str("0005-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0005");
    jsonld_test_positive(remote_test_file_to_str("0006-in.jsonld"), remote_test_file_to_str("0006-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0006");
    jsonld_test_positive(remote_test_file_to_str("0007-in.jsonld"), remote_test_file_to_str("0007-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0007");
    jsonld_test_positive(remote_test_file_to_str("0008-in.jsonld"), remote_test_file_to_str("0008-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0008");
    jsonld_test_positive(remote_test_file_to_str("0009-in.jsonld"), remote_test_file_to_str("0009-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0009");
    jsonld_test_positive(remote_test_file_to_str("0010-in.jsonld"), remote_test_file_to_str("0010-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0010");
    jsonld_test_positive(remote_test_file_to_str("0011-in.jsonld"), remote_test_file_to_str("0011-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0011");
    jsonld_test_positive(remote_test_file_to_str("0012-in.jsonld"), remote_test_file_to_str("0012-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0012");
    jsonld_test_positive(remote_test_file_to_str("0013-in.jsonld"), remote_test_file_to_str("0013-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0013");
    jsonld_test_positive(remote_test_file_to_str("0014-in.jsonld"), remote_test_file_to_str("0014-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0014");
    jsonld_test_positive(remote_test_file_to_str("0015-in.jsonld"), remote_test_file_to_str("0015-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0015");
    jsonld_test_positive(remote_test_file_to_str("0016-in.jsonld"), remote_test_file_to_str("0016-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/0016-in.jsonld");
    jsonld_test_positive(remote_test_file_to_str("0017-in.jsonld"), remote_test_file_to_str("0017-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/0017-in.jsonld");
    jsonld_test_positive(remote_test_file_to_str("0018-in.jsonld"), remote_test_file_to_str("0018-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/0018-in.jsonld");
    jsonld_test_positive(remote_test_file_to_str("0019-in.jsonld"), remote_test_file_to_str("0019-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0019");
    jsonld_test_positive(remote_test_file_to_str("0020-in.jsonld"), remote_test_file_to_str("0020-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0020");
    jsonld_test_positive(remote_test_file_to_str("0022-in.jsonld"), remote_test_file_to_str("0022-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0022");
    jsonld_test_positive(remote_test_file_to_str("0023-in.jsonld"), remote_test_file_to_str("0023-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0023");
    jsonld_test_positive(remote_test_file_to_str("0024-in.jsonld"), remote_test_file_to_str("0024-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0024");
    jsonld_test_positive(remote_test_file_to_str("0025-in.jsonld"), remote_test_file_to_str("0025-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0025");
    jsonld_test_positive(remote_test_file_to_str("0026-in.jsonld"), remote_test_file_to_str("0026-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0026");
    jsonld_test_positive(remote_test_file_to_str("0027-in.jsonld"), remote_test_file_to_str("0027-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0027");
    jsonld_test_positive(remote_test_file_to_str("0028-in.jsonld"), remote_test_file_to_str("0028-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0028");
    jsonld_test_positive(remote_test_file_to_str("0029-in.jsonld"), remote_test_file_to_str("0029-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0029");
    jsonld_test_positive(remote_test_file_to_str("0030-in.jsonld"), remote_test_file_to_str("0030-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0030");
    jsonld_test_positive(remote_test_file_to_str("0031-in.jsonld"), remote_test_file_to_str("0031-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0031");
    jsonld_test_positive(remote_test_file_to_str("0032-in.jsonld"), remote_test_file_to_str("0032-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0032");
    jsonld_test_positive(remote_test_file_to_str("0033-in.jsonld"), remote_test_file_to_str("0033-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0033");
    jsonld_test_positive(remote_test_file_to_str("0034-in.jsonld"), remote_test_file_to_str("0034-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0034");
    // 9.9 as int
    //jsonld_test_positive(remote_test_file_to_str("0035-in.jsonld"), remote_test_file_to_str("0035-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0035");
    parse_test_helpers::parser_test_positive(R"({
  "@context": {
    "double": {
      "@id": "http://example.com/double",
      "@type": "http://www.w3.org/2001/XMLSchema#double"
    },
    "integer": {
      "@id": "http://example.com/integer",
      "@type": "http://www.w3.org/2001/XMLSchema#integer"
    }
  },
  "double": [1, 2.2 ],
  "integer": [8, 9 ]
})", R"(_:b0 <http://example.com/double> "1.0E0"^^<http://www.w3.org/2001/XMLSchema#double> .
_:b0 <http://example.com/double> "2.2E0"^^<http://www.w3.org/2001/XMLSchema#double> .
_:b0 <http://example.com/integer> "8"^^<http://www.w3.org/2001/XMLSchema#integer> .
_:b0 <http://example.com/integer> "9"^^<http://www.w3.org/2001/XMLSchema#integer> .)", "https://w3c.github.io/json-ld-streaming/tests/t0035", ParsingFlag::JsonLd, ParsingFlag::NQuads, &resolve_test_url);

    jsonld_test_positive(remote_test_file_to_str("0036-in.jsonld"), remote_test_file_to_str("0036-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0036");
    jsonld_test_positive(remote_test_file_to_str("0113-in.jsonld"), remote_test_file_to_str("0113-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0113");
    jsonld_test_positive(remote_test_file_to_str("0114-in.jsonld"), remote_test_file_to_str("0114-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0114");
    jsonld_test_positive(remote_test_file_to_str("0115-in.jsonld"), remote_test_file_to_str("0115-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0115");
    jsonld_test_positive(remote_test_file_to_str("0116-in.jsonld"), remote_test_file_to_str("0116-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0116");
    jsonld_test_positive(remote_test_file_to_str("0117-in.jsonld"), remote_test_file_to_str("0117-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0117");
    // bn as predicate
    //jsonld_test_positive(remote_test_file_to_str("0118-in.jsonld"), remote_test_file_to_str("0118-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0118");
    jsonld_test_positive(remote_test_file_to_str("0119-in.jsonld"), remote_test_file_to_str("0119-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0119");
    jsonld_test_positive(remote_test_file_to_str("0120-in.jsonld"), remote_test_file_to_str("0120-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0120");
    jsonld_test_positive(remote_test_file_to_str("0121-in.jsonld"), remote_test_file_to_str("0121-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0121");
    jsonld_test_positive(remote_test_file_to_str("0122-in.jsonld"), remote_test_file_to_str("0122-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0122");
    jsonld_test_positive(remote_test_file_to_str("0123-in.jsonld"), remote_test_file_to_str("0123-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0123");
    jsonld_test_positive(remote_test_file_to_str("0124-in.jsonld"), remote_test_file_to_str("0124-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0124");
    jsonld_test_positive(remote_test_file_to_str("e124-in.jsonld"), remote_test_file_to_str("e124-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te124");
    jsonld_test_positive(remote_test_file_to_str("0125-in.jsonld"), remote_test_file_to_str("0125-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0125");
    jsonld_test_positive(remote_test_file_to_str("e125-in.jsonld"), remote_test_file_to_str("e125-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te125");
    jsonld_test_positive(remote_test_file_to_str("0126-in.jsonld"), remote_test_file_to_str("0126-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0126");
    jsonld_test_positive(remote_test_file_to_str("0127-in.jsonld"), remote_test_file_to_str("0127-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0127");
    jsonld_test_positive(remote_test_file_to_str("0128-in.jsonld"), remote_test_file_to_str("0128-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0128");
    jsonld_test_positive(remote_test_file_to_str("0129-in.jsonld"), remote_test_file_to_str("0129-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0129");
    jsonld_test_positive(remote_test_file_to_str("0130-in.jsonld"), remote_test_file_to_str("0130-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0130");
    jsonld_test_positive(remote_test_file_to_str("0131-in.jsonld"), remote_test_file_to_str("0131-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0131");
    jsonld_test_positive(remote_test_file_to_str("0132-in.jsonld"), remote_test_file_to_str("0132-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/t0132");
    jsonld_test_positive(remote_test_file_to_str("c001-in.jsonld"), remote_test_file_to_str("c001-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc001");
    jsonld_test_positive(remote_test_file_to_str("c002-in.jsonld"), remote_test_file_to_str("c002-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc002");
    jsonld_test_positive(remote_test_file_to_str("c003-in.jsonld"), remote_test_file_to_str("c003-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc003");
    jsonld_test_positive(remote_test_file_to_str("c004-in.jsonld"), remote_test_file_to_str("c004-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc004");
    jsonld_test_positive(remote_test_file_to_str("c005-in.jsonld"), remote_test_file_to_str("c005-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc005");
    jsonld_test_positive(remote_test_file_to_str("c006-in.jsonld"), remote_test_file_to_str("c006-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc006");
    jsonld_test_positive(remote_test_file_to_str("c007-in.jsonld"), remote_test_file_to_str("c007-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc007");
    jsonld_test_positive(remote_test_file_to_str("c008-in.jsonld"), remote_test_file_to_str("c008-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc008");
    jsonld_test_positive(remote_test_file_to_str("c009-in.jsonld"), remote_test_file_to_str("c009-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc009");
    jsonld_test_positive(remote_test_file_to_str("c010-in.jsonld"), remote_test_file_to_str("c010-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc010");
    jsonld_test_positive(remote_test_file_to_str("c011-in.jsonld"), remote_test_file_to_str("c011-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc011");
    jsonld_test_positive(remote_test_file_to_str("c012-in.jsonld"), remote_test_file_to_str("c012-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc012");
    jsonld_test_positive(remote_test_file_to_str("c013-in.jsonld"), remote_test_file_to_str("c013-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc013");
    jsonld_test_positive(remote_test_file_to_str("c014-in.jsonld"), remote_test_file_to_str("c014-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc014");
    jsonld_test_positive(remote_test_file_to_str("c015-in.jsonld"), remote_test_file_to_str("c015-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc015");
    jsonld_test_positive(remote_test_file_to_str("c016-in.jsonld"), remote_test_file_to_str("c016-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc016");
    jsonld_test_positive(remote_test_file_to_str("c017-in.jsonld"), remote_test_file_to_str("c017-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc017");
    jsonld_test_positive(remote_test_file_to_str("c018-in.jsonld"), remote_test_file_to_str("c018-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc018");
    jsonld_test_positive(remote_test_file_to_str("c019-in.jsonld"), remote_test_file_to_str("c019-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc019");
    jsonld_test_positive(remote_test_file_to_str("c020-in.jsonld"), remote_test_file_to_str("c020-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc020");
    jsonld_test_positive(remote_test_file_to_str("c021-in.jsonld"), remote_test_file_to_str("c021-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc021");
    jsonld_test_positive(remote_test_file_to_str("c022-in.jsonld"), remote_test_file_to_str("c022-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc022");
    jsonld_test_positive(remote_test_file_to_str("c023-in.jsonld"), remote_test_file_to_str("c023-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc023");
    jsonld_test_positive(remote_test_file_to_str("c024-in.jsonld"), remote_test_file_to_str("c024-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc024");
    jsonld_test_positive(remote_test_file_to_str("c025-in.jsonld"), remote_test_file_to_str("c025-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc025");
    jsonld_test_positive(remote_test_file_to_str("c026-in.jsonld"), remote_test_file_to_str("c026-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc026");
    jsonld_test_positive(remote_test_file_to_str("c027-in.jsonld"), remote_test_file_to_str("c027-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc027");
    jsonld_test_positive(remote_test_file_to_str("c028-in.jsonld"), remote_test_file_to_str("c028-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc028");
    jsonld_test_positive(remote_test_file_to_str("c031-in.jsonld"), remote_test_file_to_str("c031-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc031");
    jsonld_test_positive(remote_test_file_to_str("c034-in.jsonld"), remote_test_file_to_str("c034-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc034");
    jsonld_test_positive(remote_test_file_to_str("c035-in.jsonld"), remote_test_file_to_str("c035-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tc035");
    jsonld_test_positive(remote_test_file_to_str("di01-in.jsonld"), remote_test_file_to_str("di01-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tdi01");
    jsonld_test_positive(remote_test_file_to_str("di02-in.jsonld"), remote_test_file_to_str("di02-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tdi02");
    jsonld_test_positive(remote_test_file_to_str("di03-in.jsonld"), remote_test_file_to_str("di03-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tdi03");
    jsonld_test_positive(remote_test_file_to_str("di04-in.jsonld"), remote_test_file_to_str("di04-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tdi04");
    jsonld_test_positive(remote_test_file_to_str("di05-in.jsonld"), remote_test_file_to_str("di05-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tdi05");
    jsonld_test_positive(remote_test_file_to_str("di06-in.jsonld"), remote_test_file_to_str("di06-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tdi06");
    jsonld_test_positive(remote_test_file_to_str("di07-in.jsonld"), remote_test_file_to_str("di07-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tdi07");
    jsonld_test_positive(remote_test_file_to_str("di09-in.jsonld"), remote_test_file_to_str("di09-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tdi09", false, ParsingFlag::JsonLdDirectionI18n);
    jsonld_test_positive(remote_test_file_to_str("di10-in.jsonld"), remote_test_file_to_str("di10-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tdi10", false, ParsingFlag::JsonLdDirectionI18n);
    jsonld_test_positive(remote_test_file_to_str("di11-in.jsonld"), remote_test_file_to_str("di11-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tdi11", false, ParsingFlag::JsonLdDirectionCompound);
    jsonld_test_positive(remote_test_file_to_str("di12-in.jsonld"), remote_test_file_to_str("di12-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tdi12", false, ParsingFlag::JsonLdDirectionCompound);
    jsonld_test_positive(remote_test_file_to_str("e001-in.jsonld"), remote_test_file_to_str("e001-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te001");
    jsonld_test_positive(remote_test_file_to_str("e002-in.jsonld"), remote_test_file_to_str("e002-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te002");
    jsonld_test_positive(remote_test_file_to_str("e003-in.jsonld"), remote_test_file_to_str("e003-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te003");
    jsonld_test_positive(remote_test_file_to_str("e004-in.jsonld"), remote_test_file_to_str("e004-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te004");
    jsonld_test_positive(remote_test_file_to_str("e005-in.jsonld"), remote_test_file_to_str("e005-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/e005-in.jsonld");
    jsonld_test_positive(remote_test_file_to_str("e006-in.jsonld"), remote_test_file_to_str("e006-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te006");
    jsonld_test_positive(remote_test_file_to_str("e007-in.jsonld"), remote_test_file_to_str("e007-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te007");
    jsonld_test_positive(remote_test_file_to_str("e008-in.jsonld"), remote_test_file_to_str("e008-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te008");
    jsonld_test_positive(remote_test_file_to_str("e009-in.jsonld"), remote_test_file_to_str("e009-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te009");
    jsonld_test_positive(remote_test_file_to_str("e010-in.jsonld"), remote_test_file_to_str("e010-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te010");
    jsonld_test_positive(remote_test_file_to_str("e011-in.jsonld"), remote_test_file_to_str("e011-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te011");
    jsonld_test_positive(remote_test_file_to_str("e012-in.jsonld"), remote_test_file_to_str("e012-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te012");
    jsonld_test_positive(remote_test_file_to_str("e013-in.jsonld"), remote_test_file_to_str("e013-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te013");
    // e014-out.nq expects xsd:date to expand through the term xsd. xsd is an expanded term
    // definition without @prefix, and json-ld 1.1 only treats simple term definitions as prefixes,
    // so the datatype stays xsd:date. the rest of the expected output is unchanged.
    jsonld_test_positive(remote_test_file_to_str("e014-in.jsonld"), R"(<http://example.org/test#example1> <http://example.org/test#property1> <http://example.org/test#example2> .
<http://example.org/test#example2> <http://example.org/test#property4> "foo" .
<http://example.org/test#example1> <http://example.org/test#property2> <http://example.org/test#example3> .
<http://example.org/test#example1> <http://example.org/test#property3> <http://example.org/test#example4> .
<http://example.org/test#example1> <http://example.org/test#property4> <http://example.org/test#example4> .
<http://example.org/test#example4> <http://example.org/test#property5> "2012-03-31"^^<xsd:date> .)", "https://w3c.github.io/json-ld-streaming/tests/te014");
    jsonld_test_positive(remote_test_file_to_str("e015-in.jsonld"), remote_test_file_to_str("e015-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te015");
    jsonld_test_positive(remote_test_file_to_str("e016-in.jsonld"), remote_test_file_to_str("e016-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te016");
    jsonld_test_positive(remote_test_file_to_str("e017-in.jsonld"), remote_test_file_to_str("e017-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te017");
    jsonld_test_positive(remote_test_file_to_str("e018-in.jsonld"), remote_test_file_to_str("e018-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te018");
    jsonld_test_positive(remote_test_file_to_str("e019-in.jsonld"), remote_test_file_to_str("e019-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te019");
    jsonld_test_positive(remote_test_file_to_str("e020-in.jsonld"), remote_test_file_to_str("e020-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te020");
    jsonld_test_positive(remote_test_file_to_str("e021-in.jsonld"), remote_test_file_to_str("e021-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te021");
    jsonld_test_positive(remote_test_file_to_str("e022-in.jsonld"), remote_test_file_to_str("e022-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te022");
    jsonld_test_positive(remote_test_file_to_str("e023-in.jsonld"), remote_test_file_to_str("e023-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te023");
    jsonld_test_positive(remote_test_file_to_str("e024-in.jsonld"), remote_test_file_to_str("e024-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te024");
    jsonld_test_positive(remote_test_file_to_str("e025-in.jsonld"), remote_test_file_to_str("e025-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te025");
    // the same document as er43, which is a negative test
    // jsonld_test_positive(remote_test_file_to_str("e026-in.jsonld"), remote_test_file_to_str("e026-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te026");
    jsonld_test_positive(remote_test_file_to_str("e027-in.jsonld"), remote_test_file_to_str("e027-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te027", true);
    jsonld_test_positive(remote_test_file_to_str("e028-in.jsonld"), remote_test_file_to_str("e028-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/te028");
    jsonld_test_positive(remote_test_file_to_str("e029-in.jsonld"), remote_test_file_to_str("e029-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/e029-in.jsonld");
    jsonld_test_positive(remote_test_file_to_str("e030-in.jsonld"), remote_test_file_to_str("e030-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te030");
    jsonld_test_positive(remote_test_file_to_str("e031-in.jsonld"), remote_test_file_to_str("e031-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te031");
    jsonld_test_positive(remote_test_file_to_str("e032-in.jsonld"), remote_test_file_to_str("e032-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te032");
    jsonld_test_positive(remote_test_file_to_str("e033-in.jsonld"), remote_test_file_to_str("e033-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te033");
    jsonld_test_positive(remote_test_file_to_str("e034-in.jsonld"), remote_test_file_to_str("e034-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te034");
    jsonld_test_positive(remote_test_file_to_str("e035-in.jsonld"), remote_test_file_to_str("e035-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te035");
    jsonld_test_positive(remote_test_file_to_str("e036-in.jsonld"), remote_test_file_to_str("e036-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te036");
    jsonld_test_positive(remote_test_file_to_str("e037-in.jsonld"), remote_test_file_to_str("e037-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te037");
    jsonld_test_positive(remote_test_file_to_str("e038-in.jsonld"), remote_test_file_to_str("e038-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te038");
    jsonld_test_positive(remote_test_file_to_str("e039-in.jsonld"), remote_test_file_to_str("e039-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te039");
    jsonld_test_positive(remote_test_file_to_str("e040-in.jsonld"), remote_test_file_to_str("e040-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/te040");
    jsonld_test_positive(remote_test_file_to_str("e041-in.jsonld"), remote_test_file_to_str("e041-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te041");
    jsonld_test_positive(remote_test_file_to_str("e042-in.jsonld"), remote_test_file_to_str("e042-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te042");
    jsonld_test_positive(remote_test_file_to_str("e043-in.jsonld"), remote_test_file_to_str("e043-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te043");
    jsonld_test_positive(remote_test_file_to_str("e044-in.jsonld"), remote_test_file_to_str("e044-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te044");
    jsonld_test_positive(remote_test_file_to_str("e045-in.jsonld"), remote_test_file_to_str("e045-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te045");
    jsonld_test_positive(remote_test_file_to_str("e046-in.jsonld"), remote_test_file_to_str("e046-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te046");
    jsonld_test_positive(remote_test_file_to_str("e047-in.jsonld"), remote_test_file_to_str("e047-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te047");
    jsonld_test_positive(remote_test_file_to_str("e048-in.jsonld"), remote_test_file_to_str("e048-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/te048");
    jsonld_test_positive(remote_test_file_to_str("e049-in.jsonld"), remote_test_file_to_str("e049-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te049");
    jsonld_test_positive(remote_test_file_to_str("e050-in.jsonld"), remote_test_file_to_str("e050-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te050");
    jsonld_test_positive(remote_test_file_to_str("e051-in.jsonld"), remote_test_file_to_str("e051-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te051");
    jsonld_test_positive(remote_test_file_to_str("e052-in.jsonld"), remote_test_file_to_str("e052-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te052");
    jsonld_test_positive(remote_test_file_to_str("e053-in.jsonld"), remote_test_file_to_str("e053-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te053");
    jsonld_test_positive(remote_test_file_to_str("e054-in.jsonld"), remote_test_file_to_str("e054-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te054");
    jsonld_test_positive(remote_test_file_to_str("e055-in.jsonld"), remote_test_file_to_str("e055-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te055");
    jsonld_test_positive(remote_test_file_to_str("e056-in.jsonld"), remote_test_file_to_str("e056-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/te056");
    jsonld_test_positive(remote_test_file_to_str("e057-in.jsonld"), remote_test_file_to_str("e057-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/te057");
    jsonld_test_positive(remote_test_file_to_str("e058-in.jsonld"), remote_test_file_to_str("e058-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te058");
    jsonld_test_positive(remote_test_file_to_str("e059-in.jsonld"), remote_test_file_to_str("e059-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/te059");
    jsonld_test_positive(remote_test_file_to_str("e060-in.jsonld"), remote_test_file_to_str("e060-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/e060-in.jsonld", true);
    jsonld_test_positive(remote_test_file_to_str("e061-in.jsonld"), remote_test_file_to_str("e061-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te061");
    jsonld_test_positive(remote_test_file_to_str("e062-in.jsonld"), remote_test_file_to_str("e062-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te062");
    jsonld_test_positive(remote_test_file_to_str("e063-in.jsonld"), remote_test_file_to_str("e063-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te063");
    jsonld_test_positive(remote_test_file_to_str("e064-in.jsonld"), remote_test_file_to_str("e064-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te064");
    jsonld_test_positive(remote_test_file_to_str("e065-in.jsonld"), remote_test_file_to_str("e065-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te065");
    jsonld_test_positive(remote_test_file_to_str("e066-in.jsonld"), remote_test_file_to_str("e066-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/te066");
    jsonld_test_positive(remote_test_file_to_str("e067-in.jsonld"), remote_test_file_to_str("e067-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te067");
    jsonld_test_positive(remote_test_file_to_str("e068-in.jsonld"), remote_test_file_to_str("e068-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te068");
    jsonld_test_positive(remote_test_file_to_str("e069-in.jsonld"), remote_test_file_to_str("e069-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te069");
    jsonld_test_positive(remote_test_file_to_str("e070-in.jsonld"), remote_test_file_to_str("e070-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te070");
    // same as er44 (negative test)
    // jsonld_test_positive(remote_test_file_to_str("e071-in.jsonld"), remote_test_file_to_str("e071-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te071");
    jsonld_test_positive(remote_test_file_to_str("e072-in.jsonld"), remote_test_file_to_str("e072-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te072");
    jsonld_test_positive(remote_test_file_to_str("e073-in.jsonld"), remote_test_file_to_str("e073-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te073");
    jsonld_test_positive(remote_test_file_to_str("e074-in.jsonld"), remote_test_file_to_str("e074-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te074");
    // bn vocab is deprecated
    //jsonld_test_positive(remote_test_file_to_str("e075-in.jsonld"), remote_test_file_to_str("e075-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te075");
    jsonld_test_positive(remote_test_file_to_str("e076-in.jsonld"), remote_test_file_to_str("e076-out.nq"), "http://example/base/");
    // uses a remote context already loaded before processing
    //jsonld_test_positive(remote_test_file_to_str("e077-in.jsonld"), remote_test_file_to_str("e077-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te077");
    jsonld_test_positive(remote_test_file_to_str("e078-in.jsonld"), remote_test_file_to_str("e078-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/stream-toRdf/e078-in.jsonld");
    jsonld_test_positive(remote_test_file_to_str("e079-in.jsonld"), remote_test_file_to_str("e079-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te079");
    jsonld_test_positive(remote_test_file_to_str("e080-in.jsonld"), remote_test_file_to_str("e080-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te080");
    jsonld_test_positive(remote_test_file_to_str("e081-in.jsonld"), remote_test_file_to_str("e081-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te081");
    jsonld_test_positive(remote_test_file_to_str("e082-in.jsonld"), remote_test_file_to_str("e082-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te082");
    jsonld_test_positive(remote_test_file_to_str("e083-in.jsonld"), remote_test_file_to_str("e083-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te083");
    jsonld_test_positive(remote_test_file_to_str("e084-in.jsonld"), remote_test_file_to_str("e084-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te084");
    jsonld_test_positive(remote_test_file_to_str("e085-in.jsonld"), remote_test_file_to_str("e085-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te085");
    jsonld_test_positive(remote_test_file_to_str("e086-in.jsonld"), remote_test_file_to_str("e086-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te086");
    jsonld_test_positive(remote_test_file_to_str("e087-in.jsonld"), remote_test_file_to_str("e087-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te087");
    jsonld_test_positive(remote_test_file_to_str("e088-in.jsonld"), remote_test_file_to_str("e088-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te088");
    jsonld_test_positive(remote_test_file_to_str("e089-in.jsonld"), remote_test_file_to_str("e089-out.nq"), "http://example/base/");
    jsonld_test_positive(remote_test_file_to_str("e090-in.jsonld"), remote_test_file_to_str("e090-out.nq"), "http://example/base/");
    jsonld_test_positive(remote_test_file_to_str("e091-in.jsonld"), remote_test_file_to_str("e091-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te091");
    jsonld_test_positive(remote_test_file_to_str("e092-in.jsonld"), remote_test_file_to_str("e092-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te092");
    jsonld_test_positive(remote_test_file_to_str("e093-in.jsonld"), remote_test_file_to_str("e093-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te093");
    jsonld_test_positive(remote_test_file_to_str("e094-in.jsonld"), remote_test_file_to_str("e094-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te094");
    jsonld_test_positive(remote_test_file_to_str("e095-in.jsonld"), remote_test_file_to_str("e095-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te095");
    jsonld_test_positive(remote_test_file_to_str("e096-in.jsonld"), remote_test_file_to_str("e096-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te096");
    jsonld_test_positive(remote_test_file_to_str("e097-in.jsonld"), remote_test_file_to_str("e097-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te097");
    jsonld_test_positive(remote_test_file_to_str("e098-in.jsonld"), remote_test_file_to_str("e098-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te098");
    jsonld_test_positive(remote_test_file_to_str("e099-in.jsonld"), remote_test_file_to_str("e099-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te099");
    jsonld_test_positive(remote_test_file_to_str("e100-in.jsonld"), remote_test_file_to_str("e100-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te100");
    jsonld_test_positive(remote_test_file_to_str("e101-in.jsonld"), remote_test_file_to_str("e101-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te101");
    jsonld_test_positive(remote_test_file_to_str("e102-in.jsonld"), remote_test_file_to_str("e102-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te102");
    jsonld_test_positive(remote_test_file_to_str("e103-in.jsonld"), remote_test_file_to_str("e103-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te103");
    jsonld_test_positive(remote_test_file_to_str("e104-in.jsonld"), remote_test_file_to_str("e104-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te104");
    jsonld_test_positive(remote_test_file_to_str("e105-in.jsonld"), remote_test_file_to_str("e105-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te105");
    jsonld_test_positive(remote_test_file_to_str("e106-in.jsonld"), remote_test_file_to_str("e106-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te106");
    jsonld_test_positive(remote_test_file_to_str("e107-in.jsonld"), remote_test_file_to_str("e107-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te107");
    jsonld_test_positive(remote_test_file_to_str("e108-in.jsonld"), remote_test_file_to_str("e108-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te108", true);
    // IRIView takes the text before the first ':' as a scheme even when a '?' or '#' comes first,
    // so a fragment containing ':' is reported as an invalid scheme
    // jsonld_test_positive(remote_test_file_to_str("e109-in.jsonld"), remote_test_file_to_str("e109-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te109");
    jsonld_test_positive(remote_test_file_to_str("e110-in.jsonld"), remote_test_file_to_str("e110-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te110");
    // broken vocab iri
    //jsonld_test_positive(remote_test_file_to_str("e111-in.jsonld"), remote_test_file_to_str("e111-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te111");
    //jsonld_test_positive(remote_test_file_to_str("e112-in.jsonld"), remote_test_file_to_str("e112-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te112");
    jsonld_test_positive(remote_test_file_to_str("e113-in.jsonld"), remote_test_file_to_str("e113-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te113");
    jsonld_test_positive(remote_test_file_to_str("e114-in.jsonld"), remote_test_file_to_str("e114-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te114");
    jsonld_test_positive(remote_test_file_to_str("e117-in.jsonld"), remote_test_file_to_str("e117-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te117");
    jsonld_test_positive(remote_test_file_to_str("e118-in.jsonld"), remote_test_file_to_str("e118-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te118");
    jsonld_test_positive(remote_test_file_to_str("e119-in.jsonld"), remote_test_file_to_str("e119-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te119");
    jsonld_test_positive(remote_test_file_to_str("e120-in.jsonld"), remote_test_file_to_str("e120-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te120");
    jsonld_test_positive(remote_test_file_to_str("e121-in.jsonld"), remote_test_file_to_str("e121-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te121");
    jsonld_test_positive(remote_test_file_to_str("e122-in.jsonld"), remote_test_file_to_str("e122-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te122");
    jsonld_test_positive(remote_test_file_to_str("e126-in.jsonld"), remote_test_file_to_str("e126-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te126");
    jsonld_test_positive(remote_test_file_to_str("e127-in.jsonld"), remote_test_file_to_str("e127-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te127");
    jsonld_test_positive(remote_test_file_to_str("e128-in.jsonld"), remote_test_file_to_str("e128-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te128");
    jsonld_test_positive(remote_test_file_to_str("e129-in.jsonld"), remote_test_file_to_str("e129-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te129");
    jsonld_test_positive(remote_test_file_to_str("e130-in.jsonld"), remote_test_file_to_str("e130-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/te130");
    jsonld_test_positive(remote_test_file_to_str("in01-in.jsonld"), remote_test_file_to_str("in01-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tin01");
    jsonld_test_positive(remote_test_file_to_str("in02-in.jsonld"), remote_test_file_to_str("in02-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tin02");
    jsonld_test_positive(remote_test_file_to_str("in03-in.jsonld"), remote_test_file_to_str("in03-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tin03");
    jsonld_test_positive(remote_test_file_to_str("in04-in.jsonld"), remote_test_file_to_str("in04-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tin04");
    jsonld_test_positive(remote_test_file_to_str("in05-in.jsonld"), remote_test_file_to_str("in05-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tin05");
    jsonld_test_positive(remote_test_file_to_str("in06-in.jsonld"), remote_test_file_to_str("in06-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tin06", true);
    jsonld_test_positive(remote_test_file_to_str("js01-in.jsonld"), remote_test_file_to_str("js01-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs01");
    jsonld_test_positive(remote_test_file_to_str("js02-in.jsonld"), remote_test_file_to_str("js02-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs02");
    jsonld_test_positive(remote_test_file_to_str("js03-in.jsonld"), remote_test_file_to_str("js03-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs03");
    jsonld_test_positive(remote_test_file_to_str("js04-in.jsonld"), remote_test_file_to_str("js04-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs04");
    jsonld_test_positive(remote_test_file_to_str("js05-in.jsonld"), remote_test_file_to_str("js05-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs05");
    // rdf:JSON literals are not canonicalized, so the expected output keeps the json of the document
    jsonld_test_positive(remote_test_file_to_str("js06-in.jsonld"), R"(_:bn_0 <http://example.org/vocab#object> "{\"foo\": \"bar\"}"^^<http://www.w3.org/1999/02/22-rdf-syntax-ns#JSON> .)", "https://w3c.github.io/json-ld-streaming/tests/tjs06");
    jsonld_test_positive(remote_test_file_to_str("js07-in.jsonld"), R"(_:bn_0 <http://example.org/vocab#array> "[{\"foo\": \"bar\"}]"^^<http://www.w3.org/1999/02/22-rdf-syntax-ns#JSON> .)", "https://w3c.github.io/json-ld-streaming/tests/tjs07");
    jsonld_test_positive(remote_test_file_to_str("js15-in.jsonld"), R"(_:bn_0 <http://example.org/vocab#object> "{\"foo\": \"bar\"}"^^<http://www.w3.org/1999/02/22-rdf-syntax-ns#JSON> .)", "https://w3c.github.io/json-ld-streaming/tests/tjs15");
    jsonld_test_positive(remote_test_file_to_str("js16-in.jsonld"), R"(_:bn_0 <http://example.org/vocab#object> "{\"foo\": \"bar\"}"^^<http://www.w3.org/1999/02/22-rdf-syntax-ns#JSON> .)", "https://w3c.github.io/json-ld-streaming/tests/tjs16");
    // jsonld_test_positive(remote_test_file_to_str("js06-in.jsonld"), remote_test_file_to_str("js06-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs06");
    // jsonld_test_positive(remote_test_file_to_str("js07-in.jsonld"), remote_test_file_to_str("js07-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs07");
    // jsonld_test_positive(remote_test_file_to_str("js08-in.jsonld"), remote_test_file_to_str("js08-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs08");
    // jsonld_test_positive(remote_test_file_to_str("js09-in.jsonld"), remote_test_file_to_str("js09-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs09");
    // jsonld_test_positive(remote_test_file_to_str("js10-in.jsonld"), remote_test_file_to_str("js10-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs10");
    // jsonld_test_positive(remote_test_file_to_str("js11-in.jsonld"), remote_test_file_to_str("js11-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs11");
    // jsonld_test_positive(remote_test_file_to_str("js12-in.jsonld"), remote_test_file_to_str("js12-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs12");
    // jsonld_test_positive(remote_test_file_to_str("js13-in.jsonld"), remote_test_file_to_str("js13-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs13");
    // jsonld_test_positive(remote_test_file_to_str("js14-in.jsonld"), remote_test_file_to_str("js14-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs14");
    // jsonld_test_positive(remote_test_file_to_str("js15-in.jsonld"), remote_test_file_to_str("js15-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs15");
    // jsonld_test_positive(remote_test_file_to_str("js16-in.jsonld"), remote_test_file_to_str("js16-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs16");
    jsonld_test_positive(remote_test_file_to_str("js17-in.jsonld"), remote_test_file_to_str("js17-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs17");
    jsonld_test_positive(remote_test_file_to_str("js18-in.jsonld"), remote_test_file_to_str("js18-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs18");
    // jsonld_test_positive(remote_test_file_to_str("js19-in.jsonld"), remote_test_file_to_str("js19-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs19");
    // jsonld_test_positive(remote_test_file_to_str("js20-in.jsonld"), remote_test_file_to_str("js20-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs20");
    // jsonld_test_positive(remote_test_file_to_str("js21-in.jsonld"), remote_test_file_to_str("js21-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs21");
    jsonld_test_positive(remote_test_file_to_str("js22-in.jsonld"), remote_test_file_to_str("js22-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs22");
    jsonld_test_positive(remote_test_file_to_str("js23-in.jsonld"), remote_test_file_to_str("js23-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tjs23");
    jsonld_test_positive(remote_test_file_to_str("li01-in.jsonld"), remote_test_file_to_str("li01-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tli01");
    jsonld_test_positive(remote_test_file_to_str("li02-in.jsonld"), remote_test_file_to_str("li02-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tli02");
    jsonld_test_positive(remote_test_file_to_str("li03-in.jsonld"), remote_test_file_to_str("li03-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tli03");
    jsonld_test_positive(remote_test_file_to_str("li04-in.jsonld"), remote_test_file_to_str("li04-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tli04");
    jsonld_test_positive(remote_test_file_to_str("li05-in.jsonld"), remote_test_file_to_str("li05-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tli05");
    jsonld_test_positive(remote_test_file_to_str("li06-in.jsonld"), remote_test_file_to_str("li06-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tli06");
    jsonld_test_positive(remote_test_file_to_str("li07-in.jsonld"), remote_test_file_to_str("li07-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tli07");
    jsonld_test_positive(remote_test_file_to_str("li08-in.jsonld"), remote_test_file_to_str("li08-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tli08");
    jsonld_test_positive(remote_test_file_to_str("li09-in.jsonld"), remote_test_file_to_str("li09-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tli09");
    jsonld_test_positive(remote_test_file_to_str("li10-in.jsonld"), remote_test_file_to_str("li10-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tli10");
    jsonld_test_positive(remote_test_file_to_str("m001-in.jsonld"), remote_test_file_to_str("m001-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm001");
    jsonld_test_positive(remote_test_file_to_str("m002-in.jsonld"), remote_test_file_to_str("m002-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm002");
    jsonld_test_positive(remote_test_file_to_str("m003-in.jsonld"), remote_test_file_to_str("m003-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm003");
    jsonld_test_positive(remote_test_file_to_str("m004-in.jsonld"), remote_test_file_to_str("m004-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm004");
    jsonld_test_positive(remote_test_file_to_str("m005-in.jsonld"), remote_test_file_to_str("m005-out.nq"), "http://example.org/");
    jsonld_test_positive(remote_test_file_to_str("m006-in.jsonld"), remote_test_file_to_str("m006-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm006");
    jsonld_test_positive(remote_test_file_to_str("m007-in.jsonld"), remote_test_file_to_str("m007-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm007");
    jsonld_test_positive(remote_test_file_to_str("m008-in.jsonld"), remote_test_file_to_str("m008-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm008");
    jsonld_test_positive(remote_test_file_to_str("m009-in.jsonld"), remote_test_file_to_str("m009-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm009");
    jsonld_test_positive(remote_test_file_to_str("m010-in.jsonld"), remote_test_file_to_str("m010-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm010");
    jsonld_test_positive(remote_test_file_to_str("m011-in.jsonld"), remote_test_file_to_str("m011-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm011");
    jsonld_test_positive(remote_test_file_to_str("m012-in.jsonld"), remote_test_file_to_str("m012-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm012");
    jsonld_test_positive(remote_test_file_to_str("m013-in.jsonld"), remote_test_file_to_str("m013-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm013");
    jsonld_test_positive(remote_test_file_to_str("m014-in.jsonld"), remote_test_file_to_str("m014-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm014");
    jsonld_test_positive(remote_test_file_to_str("m015-in.jsonld"), remote_test_file_to_str("m015-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm015");
    jsonld_test_positive(remote_test_file_to_str("m016-in.jsonld"), remote_test_file_to_str("m016-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm016");
    jsonld_test_positive(remote_test_file_to_str("m017-in.jsonld"), remote_test_file_to_str("m017-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm017");
    jsonld_test_positive(remote_test_file_to_str("m018-in.jsonld"), remote_test_file_to_str("m018-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm018");
    jsonld_test_positive(remote_test_file_to_str("m019-in.jsonld"), remote_test_file_to_str("m019-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tm019");
    jsonld_test_positive(remote_test_file_to_str("n001-in.jsonld"), remote_test_file_to_str("n001-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tn001");
    jsonld_test_positive(remote_test_file_to_str("n002-in.jsonld"), remote_test_file_to_str("n002-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tn002");
    jsonld_test_positive(remote_test_file_to_str("n003-in.jsonld"), remote_test_file_to_str("n003-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tn003");
    jsonld_test_positive(remote_test_file_to_str("n004-in.jsonld"), remote_test_file_to_str("n004-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tn004");
    jsonld_test_positive(remote_test_file_to_str("n005-in.jsonld"), remote_test_file_to_str("n005-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tn005");
    jsonld_test_positive(remote_test_file_to_str("n006-in.jsonld"), remote_test_file_to_str("n006-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tn006");
    jsonld_test_positive(remote_test_file_to_str("n007-in.jsonld"), remote_test_file_to_str("n007-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tn007");
    jsonld_test_positive(remote_test_file_to_str("n008-in.jsonld"), remote_test_file_to_str("n008-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tn008");
    jsonld_test_positive(remote_test_file_to_str("p001-in.jsonld"), remote_test_file_to_str("p001-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tp001");
    jsonld_test_positive(remote_test_file_to_str("p002-in.jsonld"), remote_test_file_to_str("p002-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tp002");
    jsonld_test_positive(remote_test_file_to_str("p003-in.jsonld"), remote_test_file_to_str("p003-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tp003");
    jsonld_test_positive(remote_test_file_to_str("p004-in.jsonld"), remote_test_file_to_str("p004-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tp004");
    jsonld_test_positive(remote_test_file_to_str("pi06-in.jsonld"), remote_test_file_to_str("pi06-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpi06");
    jsonld_test_positive(remote_test_file_to_str("pi07-in.jsonld"), remote_test_file_to_str("pi07-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpi07");
    jsonld_test_positive(remote_test_file_to_str("pi08-in.jsonld"), remote_test_file_to_str("pi08-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpi08");
    jsonld_test_positive(remote_test_file_to_str("pi09-in.jsonld"), remote_test_file_to_str("pi09-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpi09");
    jsonld_test_positive(remote_test_file_to_str("pi10-in.jsonld"), remote_test_file_to_str("pi10-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpi10");
    jsonld_test_positive(remote_test_file_to_str("pi11-in.jsonld"), remote_test_file_to_str("pi11-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpi11");
    jsonld_test_positive(remote_test_file_to_str("pr02-in.jsonld"), remote_test_file_to_str("pr02-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr02");
    jsonld_test_positive(remote_test_file_to_str("pr06-in.jsonld"), remote_test_file_to_str("pr06-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr06");
    jsonld_test_positive(remote_test_file_to_str("pr10-in.jsonld"), remote_test_file_to_str("pr10-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr10");
    jsonld_test_positive(remote_test_file_to_str("pr13-in.jsonld"), remote_test_file_to_str("pr13-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr13");
    jsonld_test_positive(remote_test_file_to_str("pr14-in.jsonld"), remote_test_file_to_str("pr14-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr14");
    jsonld_test_positive(remote_test_file_to_str("pr15-in.jsonld"), remote_test_file_to_str("pr15-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr15");
    jsonld_test_positive(remote_test_file_to_str("pr16-in.jsonld"), remote_test_file_to_str("pr16-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr16");
    jsonld_test_positive(remote_test_file_to_str("pr19-in.jsonld"), remote_test_file_to_str("pr19-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr19");
    jsonld_test_positive(remote_test_file_to_str("pr22-in.jsonld"), remote_test_file_to_str("pr22-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr22");
    jsonld_test_positive(remote_test_file_to_str("pr23-in.jsonld"), remote_test_file_to_str("pr23-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr23");
    jsonld_test_positive(remote_test_file_to_str("pr24-in.jsonld"), remote_test_file_to_str("pr24-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr24");
    jsonld_test_positive(remote_test_file_to_str("pr25-in.jsonld"), remote_test_file_to_str("pr25-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr25");
    jsonld_test_positive(remote_test_file_to_str("pr27-in.jsonld"), remote_test_file_to_str("pr27-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr27");
    jsonld_test_positive(remote_test_file_to_str("pr29-in.jsonld"), remote_test_file_to_str("pr29-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr29");
    jsonld_test_positive(remote_test_file_to_str("pr30-in.jsonld"), remote_test_file_to_str("pr30-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr30");
    jsonld_test_positive(remote_test_file_to_str("pr34-in.jsonld"), remote_test_file_to_str("pr34-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr34");
    jsonld_test_positive(remote_test_file_to_str("pr35-in.jsonld"), remote_test_file_to_str("pr35-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr35");
    jsonld_test_positive(remote_test_file_to_str("pr36-in.jsonld"), remote_test_file_to_str("pr36-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr36");
    jsonld_test_positive(remote_test_file_to_str("pr37-in.jsonld"), remote_test_file_to_str("pr37-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr37");
    jsonld_test_positive(remote_test_file_to_str("pr38-in.jsonld"), remote_test_file_to_str("pr38-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr38");
    jsonld_test_positive(remote_test_file_to_str("pr39-in.jsonld"), remote_test_file_to_str("pr39-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr39");
    jsonld_test_positive(remote_test_file_to_str("pr40-in.jsonld"), remote_test_file_to_str("pr40-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tpr40");
    jsonld_test_positive(remote_test_file_to_str("rt01-in.jsonld"), remote_test_file_to_str("rt01-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/trt01");
    jsonld_test_positive(remote_test_file_to_str("so05-in.jsonld"), remote_test_file_to_str("so05-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tso05");
    jsonld_test_positive(remote_test_file_to_str("so06-in.jsonld"), remote_test_file_to_str("so06-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tso06");
    jsonld_test_positive(remote_test_file_to_str("so08-in.jsonld"), remote_test_file_to_str("so08-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tso08");
    jsonld_test_positive(remote_test_file_to_str("so09-in.jsonld"), remote_test_file_to_str("so09-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tso09");
    jsonld_test_positive(remote_test_file_to_str("so11-in.jsonld"), remote_test_file_to_str("so11-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tso11");
    jsonld_test_positive(remote_test_file_to_str("tn02-in.jsonld"), remote_test_file_to_str("tn02-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/ttn02", true);
    jsonld_test_positive(remote_test_file_to_str("v001-in.jsonld"), remote_test_file_to_str("v001-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv001");
    jsonld_test_positive(remote_test_file_to_str("v002-in.jsonld"), remote_test_file_to_str("v002-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv002");
    jsonld_test_positive(remote_test_file_to_str("v003-in.jsonld"), remote_test_file_to_str("v003-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv003");
    jsonld_test_positive(remote_test_file_to_str("v004-in.jsonld"), remote_test_file_to_str("v004-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv004");
    jsonld_test_positive(remote_test_file_to_str("v005-in.jsonld"), remote_test_file_to_str("v005-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv005");
    jsonld_test_positive(remote_test_file_to_str("v006-in.jsonld"), remote_test_file_to_str("v006-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv006");
    jsonld_test_positive(remote_test_file_to_str("v008-in.jsonld"), remote_test_file_to_str("v008-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv008");
    jsonld_test_positive(remote_test_file_to_str("v009-in.jsonld"), remote_test_file_to_str("v009-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv009");
    jsonld_test_positive(remote_test_file_to_str("v010-in.jsonld"), remote_test_file_to_str("v010-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv010");
    jsonld_test_positive(remote_test_file_to_str("v011-in.jsonld"), remote_test_file_to_str("v011-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv011");
    jsonld_test_positive(remote_test_file_to_str("v012-in.jsonld"), remote_test_file_to_str("v012-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv012");
    jsonld_test_positive(remote_test_file_to_str("v013-in.jsonld"), remote_test_file_to_str("v013-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv013");
    jsonld_test_positive(remote_test_file_to_str("v014-in.jsonld"), remote_test_file_to_str("v014-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv014");
    jsonld_test_positive(remote_test_file_to_str("v015-in.jsonld"), remote_test_file_to_str("v015-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv015");
    jsonld_test_positive(remote_test_file_to_str("v016-in.jsonld"), remote_test_file_to_str("v016-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv016");
    jsonld_test_positive(remote_test_file_to_str("v017-in.jsonld"), remote_test_file_to_str("v017-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv017");
    jsonld_test_positive(remote_test_file_to_str("v018-in.jsonld"), remote_test_file_to_str("v018-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv018");
    jsonld_test_positive(remote_test_file_to_str("v019-in.jsonld"), remote_test_file_to_str("v019-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv019");
    jsonld_test_positive(remote_test_file_to_str("v020-in.jsonld"), remote_test_file_to_str("v020-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv020");
    jsonld_test_positive(remote_test_file_to_str("v021-in.jsonld"), remote_test_file_to_str("v021-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv021");
    jsonld_test_positive(remote_test_file_to_str("v022-in.jsonld"), remote_test_file_to_str("v022-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/tv022");
    // invalid iri
    // jsonld_test_positive(remote_test_file_to_str("wf01-in.jsonld"), remote_test_file_to_str("wf01-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/twf01");
    // jsonld_test_positive(remote_test_file_to_str("wf02-in.jsonld"), remote_test_file_to_str("wf02-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/twf02");
    // jsonld_test_positive(remote_test_file_to_str("wf03-in.jsonld"), remote_test_file_to_str("wf03-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/twf03");
    // jsonld_test_positive(remote_test_file_to_str("wf04-in.jsonld"), remote_test_file_to_str("wf04-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/twf04");
    // jsonld_test_positive(remote_test_file_to_str("wf05-in.jsonld"), remote_test_file_to_str("wf05-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/twf05");
    // jsonld_test_positive(remote_test_file_to_str("wf07-in.jsonld"), remote_test_file_to_str("wf07-out.nq"), "https://w3c.github.io/json-ld-streaming/tests/twf07");
    // negative tests
    // @propagate is only invalid in json-ld 1.0, this parser implements 1.1
    // this document contains no error that the parser detects
    // jsonld_test_negative(remote_test_file_to_str("c029-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tc029");
    jsonld_test_negative(remote_test_file_to_str("c030-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tc030");
    jsonld_test_negative(remote_test_file_to_str("c032-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tc032");
    jsonld_test_negative(remote_test_file_to_str("c033-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tc033");
    jsonld_test_negative(remote_test_file_to_str("di08-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tdi08");
    // a relative IRI as a property with @vocab is only invalid in json-ld 1.0
    //jsonld_test_negative(remote_test_file_to_str("e115-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/te115");
    //jsonld_test_negative(remote_test_file_to_str("e116-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/te116");
    jsonld_test_negative(remote_test_file_to_str("e123-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/te123");
    jsonld_test_negative(remote_test_file_to_str("ec01-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tec01");
    jsonld_test_negative(remote_test_file_to_str("ec02-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tec02");
    jsonld_test_negative(remote_test_file_to_str("em01-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tem01");
    jsonld_test_negative(remote_test_file_to_str("en01-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ten01");
    jsonld_test_negative(remote_test_file_to_str("en02-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ten02");
    jsonld_test_negative(remote_test_file_to_str("en03-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ten03");
    jsonld_test_negative(remote_test_file_to_str("en04-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ten04");
    jsonld_test_negative(remote_test_file_to_str("en05-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ten05");
    jsonld_test_negative(remote_test_file_to_str("en06-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ten06");
    // needs the json-ld 1.0 processing mode, which this parser does not offer
    //jsonld_test_negative(remote_test_file_to_str("ep02-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tep02");
    jsonld_test_negative(remote_test_file_to_str("ep03-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tep03");
    jsonld_test_negative(remote_test_file_to_str("er01-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter01");
    jsonld_test_negative(remote_test_file_to_str("er02-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter02");
    jsonld_test_negative(remote_test_file_to_str("er03-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter03");
    jsonld_test_negative(remote_test_file_to_str("er04-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter04");
    jsonld_test_negative(remote_test_file_to_str("er05-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter05");
    jsonld_test_negative(remote_test_file_to_str("er06-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter06");
    jsonld_test_negative(remote_test_file_to_str("er07-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter07");
    jsonld_test_negative(remote_test_file_to_str("er08-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter08");
    jsonld_test_negative(remote_test_file_to_str("er09-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter09");
    jsonld_test_negative(remote_test_file_to_str("er10-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter10");
    jsonld_test_negative(remote_test_file_to_str("er11-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter11");
    jsonld_test_negative(remote_test_file_to_str("er12-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter12");
    jsonld_test_negative(remote_test_file_to_str("er13-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter13");
    jsonld_test_negative(remote_test_file_to_str("er14-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter14");
    jsonld_test_negative(remote_test_file_to_str("er15-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter15");
    jsonld_test_negative(remote_test_file_to_str("er17-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter17");
    jsonld_test_negative(remote_test_file_to_str("er18-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter18");
    jsonld_test_negative(remote_test_file_to_str("er19-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter19");
    jsonld_test_negative(remote_test_file_to_str("er20-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter20");
    // @container: @id is only invalid in json-ld 1.0, m001 and m002 cover the 1.1 behavior
    // jsonld_test_negative(remote_test_file_to_str("er21-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter21");
    jsonld_test_negative(remote_test_file_to_str("er22-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter22");
    jsonld_test_negative(remote_test_file_to_str("er23-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter23");
    // a list inside a list is only invalid in json-ld 1.0, li01 and li02 cover the 1.1 behavior
    // jsonld_test_negative(remote_test_file_to_str("er24-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter24");
    jsonld_test_negative(remote_test_file_to_str("er25-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter25");
    jsonld_test_negative(remote_test_file_to_str("er26-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter26");
    jsonld_test_negative(remote_test_file_to_str("er27-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter27");
    jsonld_test_negative(remote_test_file_to_str("er28-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter28");
    jsonld_test_negative(remote_test_file_to_str("er29-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter29");
    jsonld_test_negative(remote_test_file_to_str("er30-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter30");
    jsonld_test_negative(remote_test_file_to_str("er31-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter31");
    // a list inside a list is only invalid in json-ld 1.0, li01 and li02 cover the 1.1 behavior
    // jsonld_test_negative(remote_test_file_to_str("er32-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter32");
    jsonld_test_negative(remote_test_file_to_str("er33-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter33");
    jsonld_test_negative(remote_test_file_to_str("er34-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter34");
    jsonld_test_negative(remote_test_file_to_str("er35-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter35");
    jsonld_test_negative(remote_test_file_to_str("er36-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter36");
    jsonld_test_negative(remote_test_file_to_str("er37-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter37");
    jsonld_test_negative(remote_test_file_to_str("er38-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter38");
    jsonld_test_negative(remote_test_file_to_str("er39-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter39");
    jsonld_test_negative(remote_test_file_to_str("er40-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter40");
    jsonld_test_negative(remote_test_file_to_str("er41-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter41");
    // keyword redefinition is only invalid in json-ld 1.0
    // jsonld_test_negative(remote_test_file_to_str("er42-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter42");
    jsonld_test_negative(remote_test_file_to_str("er43-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter43");
    jsonld_test_negative(remote_test_file_to_str("er44-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter44");
    jsonld_test_negative(remote_test_file_to_str("er48-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter48");
    jsonld_test_negative(remote_test_file_to_str("er49-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter49");
    jsonld_test_negative(remote_test_file_to_str("er50-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter50");
    jsonld_test_negative(remote_test_file_to_str("er51-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter51");
    jsonld_test_negative(remote_test_file_to_str("er52-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter52");
    jsonld_test_negative(remote_test_file_to_str("er53-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ter53");
    jsonld_test_negative(remote_test_file_to_str("in07-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tin07");
    jsonld_test_negative(remote_test_file_to_str("in08-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tin08");
    jsonld_test_negative(remote_test_file_to_str("in09-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tin09");
    jsonld_test_negative(remote_test_file_to_str("m020-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tm020");
    jsonld_test_negative(remote_test_file_to_str("pi01-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpi01");
    jsonld_test_negative(remote_test_file_to_str("pi02-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpi02");
    jsonld_test_negative(remote_test_file_to_str("pi03-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpi03");
    jsonld_test_negative(remote_test_file_to_str("pi04-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpi04");
    jsonld_test_negative(remote_test_file_to_str("pi05-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpi05");
    jsonld_test_negative(remote_test_file_to_str("pr01-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr01");
    jsonld_test_negative(remote_test_file_to_str("pr03-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr03");
    jsonld_test_negative(remote_test_file_to_str("pr04-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr04");
    jsonld_test_negative(remote_test_file_to_str("pr05-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr05");
    jsonld_test_negative(remote_test_file_to_str("pr08-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr08");
    jsonld_test_negative(remote_test_file_to_str("pr09-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr09");
    jsonld_test_negative(remote_test_file_to_str("pr11-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr11");
    jsonld_test_negative(remote_test_file_to_str("pr12-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr12");
    jsonld_test_negative(remote_test_file_to_str("pr17-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr17");
    jsonld_test_negative(remote_test_file_to_str("pr18-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr18");
    jsonld_test_negative(remote_test_file_to_str("pr20-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr20");
    jsonld_test_negative(remote_test_file_to_str("pr21-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr21");
    jsonld_test_negative(remote_test_file_to_str("pr26-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr26");
    jsonld_test_negative(remote_test_file_to_str("pr28-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr28");
    jsonld_test_negative(remote_test_file_to_str("pr31-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr31");
    jsonld_test_negative(remote_test_file_to_str("pr32-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr32");
    jsonld_test_negative(remote_test_file_to_str("pr33-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tpr33");
    // se01 to se09 expect the key order of the json-ld streaming profile: @context before @id and
    // before the properties, @type before @id. this parser reads the whole document before it
    // expands it, so the order of the keys does not change its result.
    // jsonld_test_negative(remote_test_file_to_str("se01-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tse01");
    // jsonld_test_negative(remote_test_file_to_str("se02-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tse02");
    // jsonld_test_negative(remote_test_file_to_str("se03-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tse03");
    // jsonld_test_negative(remote_test_file_to_str("se04-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tse04");
    // jsonld_test_negative(remote_test_file_to_str("se05-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tse05");
    // jsonld_test_negative(remote_test_file_to_str("se06-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tse06");
    // jsonld_test_negative(remote_test_file_to_str("se07-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tse07");
    // jsonld_test_negative(remote_test_file_to_str("se08-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tse08");
    // jsonld_test_negative(remote_test_file_to_str("se09-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tse09");
    jsonld_test_negative(remote_test_file_to_str("so01-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tso01");
    jsonld_test_negative(remote_test_file_to_str("so02-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tso02");
    jsonld_test_negative(remote_test_file_to_str("so03-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tso03");
    jsonld_test_negative(remote_test_file_to_str("so07-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tso07");
    jsonld_test_negative(remote_test_file_to_str("so10-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tso10");
    jsonld_test_negative(remote_test_file_to_str("so12-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tso12");
    jsonld_test_negative(remote_test_file_to_str("so13-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tso13");
    // @type: @none is only invalid in json-ld 1.0
    // jsonld_test_negative(remote_test_file_to_str("tn01-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/ttn01");

    // needs to have parsed something before calling get_active_implementation
    std::cout << simdjson::get_active_implementation()->name() << " (" << simdjson::get_active_implementation()->description() << ")\n";
    CHECK(simdjson::get_active_implementation()->name() != "fallback");
}

TEST_CASE("malformed json becomes a parsing error") {
    // empty input
    jsonld_test_negative("", "http://example.com/");
    // truncated object
    jsonld_test_negative(R"({"a":)", "http://example.com/");
    // missing closing brace
    jsonld_test_negative(R"({"@id": "http://example.com/s", "http://example.com/p": "v")", "http://example.com/");
    // invalid escape sequence
    jsonld_test_negative(R"({"http://example.com/p": "\ux"})", "http://example.com/");
    // trailing garbage
    jsonld_test_negative(R"({"@id": "http://example.com/s"} garbage)", "http://example.com/");
}

TEST_CASE("numbers in a document with crlf line endings") {
    jsonld_test_positive("{\r\n\"@id\": \"http://example.com/s\",\r\n\"http://example.com/i\": 1,\r\n\"http://example.com/d\": 2.5\r\n}",
                         R"(<http://example.com/s> <http://example.com/i> "1"^^<http://www.w3.org/2001/XMLSchema#integer> .
<http://example.com/s> <http://example.com/d> "2.5E0"^^<http://www.w3.org/2001/XMLSchema#double> .)",
                         "http://example.com/");
}

TEST_CASE("integral numbers that do not fit into int64") {
    jsonld_test_positive(R"({"@id": "http://example.com/s", "http://example.com/p": 1e19, "http://example.com/n": -1e19})",
                         R"(<http://example.com/s> <http://example.com/p> "10000000000000000000"^^<http://www.w3.org/2001/XMLSchema#integer> .
<http://example.com/s> <http://example.com/n> "-10000000000000000000"^^<http://www.w3.org/2001/XMLSchema#integer> .)",
                         "http://example.com/");
}

TEST_CASE("compact iri term is checked against its own expansion") {
    // the term ex:x expands to http://example.com/x via the prefix ex, which contradicts its @id
    jsonld_test_negative(R"({"@context": {"ex": "http://example.com/", "ex:x": "http://other.example.com/x"}, "ex:x": "v"})", "http://example.com/");
    // same with a longer suffix, this was already detected
    jsonld_test_negative(R"({"@context": {"ex": "http://example.com/", "ex:xy": "http://other.example.com/xy"}, "ex:xy": "v"})", "http://example.com/");
}

TEST_CASE("a base set by a json-ld document stays in the parsing state") {
    IStreamQuadIterator::state_type state{};
    state.iri_factory.set_base("http://example.com/");

    std::stringstream json{R"({"@context": {"@base": "http://other.example.com/"}, "@id": "s", "http://example.com/p": {"@id": "o"}})"};
    for (IStreamQuadIterator it{json, ParsingFlag::JsonLd, &state}; it != std::default_sentinel; ++it) {
        CHECK(it->has_value());
    }

    CHECK(state.iri_factory.get_base() == "http://other.example.com/");

    // a turtle parse reusing the state resolves against the base the json-ld document set
    std::stringstream ttl{"<s> <http://example.com/p> <o> ."};
    IStreamQuadIterator ttl_it{ttl, ParsingFlag::Turtle, &state};
    REQUIRE(ttl_it != std::default_sentinel);
    REQUIRE(ttl_it->has_value());
    CHECK(ttl_it->value().subject().as_iri().identifier() == "http://other.example.com/s");
}

TEST_CASE("json-ld honors NoParseBlankNode") {
    // blank node label in the document
    jsonld_test_negative_flags(R"({"@id": "_:x", "http://example.com/p": "v"})", "http://example.com/", ParsingFlag::JsonLd | ParsingFlag::NoParseBlankNode);
    // blank node generated for a node object without @id
    jsonld_test_negative_flags(R"({"http://example.com/p": "v"})", "http://example.com/", ParsingFlag::JsonLd | ParsingFlag::NoParseBlankNode);
}

TEST_CASE("json-ld honors KeepBlankNodeIds") {
    SUBCASE("without a scope manager") {
        std::stringstream json{R"({"@id": "_:x", "http://example.com/p": "v"})"};
        IStreamQuadIterator it{json, ParsingFlag::JsonLd | ParsingFlag::KeepBlankNodeIds};
        REQUIRE(it != std::default_sentinel);
        REQUIRE(it->has_value());
        CHECK(it->value().subject().as_blank_node().identifier() == "x");
    }
    SUBCASE("with a scope manager") {
        bnode_mngt::MergeNodeScopeManager<> manager;
        IStreamQuadIterator::state_type state{.blank_node_scope_manager = &manager};
        std::stringstream json{R"({"@id": "_:x", "http://example.com/p": "v"})"};
        IStreamQuadIterator it{json, ParsingFlag::JsonLd | ParsingFlag::KeepBlankNodeIds, &state};
        REQUIRE(it != std::default_sentinel);
        REQUIRE(it->has_value());
        CHECK(it->value().subject().as_blank_node().identifier() == "x");
    }
}

TEST_CASE("json-ld blank nodes go through the scope manager") {
    bnode_mngt::MergeNodeScopeManager<> manager;
    IStreamQuadIterator::state_type state{.blank_node_scope_manager = &manager};

    // the same document label in the default graph and in a named graph is one node,
    // json-ld shares blank node labels over the whole document
    std::stringstream json{R"({"@graph": [
  {"@id": "_:x", "http://example.com/p": {"@id": "_:y"}},
  {"@id": "http://example.com/g", "@graph": [{"@id": "_:x", "http://example.com/q": "v"}]}
]})"};
    std::vector<Quad> quads;
    for (IStreamQuadIterator it{json, ParsingFlag::JsonLd, &state}; it != std::default_sentinel; ++it) {
        REQUIRE(it->has_value());
        quads.emplace_back(it->value());
    }
    REQUIRE(quads.size() == 2);

    // the scope manager relabels, so the document labels are gone
    CHECK(quads[0].subject().is_blank_node());
    CHECK(quads[0].subject().as_blank_node().identifier() != "x");
    CHECK(quads[1].subject().is_blank_node());
    CHECK(quads[0].subject() == quads[1].subject());
    CHECK(quads[0].object() != quads[0].subject());
}

TEST_CASE("context with more terms than the lookup index threshold") {
    // the fixtures of the w3c suite all stay below the threshold, so this covers the indexed lookup
    std::string context;
    for (size_t i = 0; i < 40; ++i) {
        context += std::format("{}\"t{}\": \"http://example.com/p{}\"", i == 0 ? "" : ", ", i, i);
    }
    // uses the first, a middle and the last term, plus a key that is no term at all
    auto const doc = std::format(R"({{"@context": {{{}}}, "@id": "http://example.com/s",
      "t0": "a", "t23": "b", "t39": "c", "http://example.com/direct": "d"}})",
                                 context);
    jsonld_test_positive(doc, R"(<http://example.com/s> <http://example.com/p0> "a" .
<http://example.com/s> <http://example.com/p23> "b" .
<http://example.com/s> <http://example.com/p39> "c" .
<http://example.com/s> <http://example.com/direct> "d" .)",
                         "http://example.com/");
}

TEST_CASE("document larger than one read block") {
    // the stream constructor reads in blocks, this needs more than one of them
    static constexpr size_t nodes = 3000;
    std::string doc{R"({"@context": {"p": "http://example.com/p"}, "@graph": [)"};
    std::string expected;
    for (size_t i = 0; i < nodes; ++i) {
        doc += std::format("{}{{\"@id\": \"http://example.com/s{}\", \"p\": \"value {}\"}}", i == 0 ? "" : ", ", i, i);
        expected += std::format("<http://example.com/s{}> <http://example.com/p> \"value {}\" .\n", i, i);
    }
    doc += "]}";
    REQUIRE(doc.size() > 64 * 1024);
    jsonld_test_positive(doc, expected, "http://example.com/");
}

TEST_CASE("numbers that no double can hold") {
    // stringify rejects these as an invalid literal, which must not escape the iterator
    jsonld_test_negative(R"({"@id": "http://example.com/s", "http://example.com/p": 1e999999})", "http://example.com/");
    jsonld_test_negative(R"({"@id": "http://example.com/s", "http://example.com/p": -1e999999})", "http://example.com/");
}

TEST_CASE("integral numbers at the int64 limit") {
    // 2^63 does not fit, 2^63-1024 (the largest double below it) does
    jsonld_test_positive(R"({"@id": "http://example.com/s", "http://example.com/p": 9223372036854775808, "http://example.com/q": 9223372036854774784})",
                         R"(<http://example.com/s> <http://example.com/p> "9223372036854775808"^^<http://www.w3.org/2001/XMLSchema#integer> .
<http://example.com/s> <http://example.com/q> "9223372036854774784"^^<http://www.w3.org/2001/XMLSchema#integer> .)",
                         "http://example.com/");
    jsonld_test_positive(R"({"@id": "http://example.com/s", "http://example.com/p": -9223372036854775808})",
                         R"(<http://example.com/s> <http://example.com/p> "-9223372036854775808"^^<http://www.w3.org/2001/XMLSchema#integer> .)",
                         "http://example.com/");
}

TEST_CASE("a parsing error after valid quads") {
    // the invalid escape is in the second array element, the first one still produces its quad
    std::stringstream json{R"([{"@id": "http://example.com/s", "http://example.com/p": "ok"}, {"@id": "http://example.com/s2", "http://example.com/p": "\ux"}])"};
    IStreamQuadIterator it{json, ParsingFlag::JsonLd};

    size_t values = 0;
    bool had_error = false;
    for (; it != std::default_sentinel; ++it) {
        if (it->has_value()) {
            ++values;
        } else {
            had_error = true;
        }
    }
    CHECK(values == 1);
    CHECK(had_error);
}

TEST_CASE("a free floating scalar is no json-ld document") {
    jsonld_test_negative("42", "http://example.com/");
    jsonld_test_negative(R"("hello")", "http://example.com/");
    jsonld_test_negative("true", "http://example.com/");
}

TEST_CASE("a document label that is no valid blank node label") {
    // KeepBlankNodeIds passes the label of the document to BlankNode::make, which rejects it
    jsonld_test_negative_flags(R"({"@id": "_:a b", "http://example.com/p": "v"})", "http://example.com/",
                               ParsingFlag::JsonLd | ParsingFlag::KeepBlankNodeIds);
}

TEST_CASE("a literal that cannot be created reports an error") {
    // the i18n form builds the datatype from the language, "a b" does not fit into an IRI
    jsonld_test_negative_flags(R"({"@context": {"@language": "a b", "@direction": "ltr"}, "@id": "http://example.com/s", "http://example.com/p": "v"})",
                               "http://example.com/", ParsingFlag::JsonLd | ParsingFlag::JsonLdDirectionI18n);
}

TEST_CASE("a language tag outside of the rdf grammar") {
    // such a literal cannot be written to n-triples, it is reported instead of emitted
    jsonld_test_negative(R"({"@id": "http://example.com/s", "http://example.com/p": {"@value": "v", "@language": "a b"}})", "http://example.com/");
    jsonld_test_negative(R"({"@context": {"@language": "de_DE"}, "@id": "http://example.com/s", "http://example.com/p": "v"})", "http://example.com/");
    // valid tags stay valid
    jsonld_test_positive(R"({"@id": "http://example.com/s", "http://example.com/p": {"@value": "v", "@language": "de-DE-1996"}})",
                         R"(<http://example.com/s> <http://example.com/p> "v"@de-DE-1996 .)", "http://example.com/");
}

TEST_CASE("a relative iri that stays invalid after resolving") {
    jsonld_test_negative(R"({"@context": {"@base": "http://example.com/"}, "@id": "a<b>", "http://example.com/p": "v"})", "http://example.com/");
}

TEST_CASE("index container with a type mapping") {
    // the values of an index map are expanded before the quads are emitted
    jsonld_test_positive(R"({"@context": {"t": {"@id": "http://example.com/p", "@container": "@index", "@type": "http://www.w3.org/2001/XMLSchema#integer"}},
      "@id": "http://example.com/s", "t": {"k1": "42", "k2": "43"}})",
                         R"(<http://example.com/s> <http://example.com/p> "42"^^<http://www.w3.org/2001/XMLSchema#integer> .
<http://example.com/s> <http://example.com/p> "43"^^<http://www.w3.org/2001/XMLSchema#integer> .)",
                         "http://example.com/");
}

TEST_CASE("index container with an index property") {
    // @index in the term definition names the property that receives the keys of the index map.
    // those keys are expanded before the quads are emitted, once as a plain and once as a typed literal
    jsonld_test_positive(R"({"@context": {
        "idx": {"@id": "http://example.com/idx", "@type": "http://www.w3.org/2001/XMLSchema#integer"},
        "t": {"@id": "http://example.com/p", "@container": "@index", "@index": "idx"}},
      "@id": "http://example.com/s", "t": {"42": {"@id": "http://example.com/o"}}})",
                         R"(<http://example.com/s> <http://example.com/p> <http://example.com/o> .
<http://example.com/o> <http://example.com/idx> "42"^^<http://www.w3.org/2001/XMLSchema#integer> .)",
                         "http://example.com/");

    jsonld_test_positive(R"({"@context": {
        "t": {"@id": "http://example.com/p", "@container": "@index", "@index": "http://example.com/idx"}},
      "@id": "http://example.com/s", "t": {"key": {"@id": "http://example.com/o"}}})",
                         R"(<http://example.com/s> <http://example.com/p> <http://example.com/o> .
<http://example.com/o> <http://example.com/idx> "key" .)",
                         "http://example.com/");
}

TEST_CASE("a null context is supported") {
    // @context null resets the context, it is not a remote reference
    jsonld_test_positive(R"({"@context": null, "@id": "http://example.com/s", "http://example.com/p": "v"})",
                         R"(<http://example.com/s> <http://example.com/p> "v" .)",
                         "http://example.com/");
}

TEST_CASE("a term with a type mapping and a string value") {
    // the value overload of value_expansion delegates strings to the string_view overload
    jsonld_test_positive(R"({"@context": {"d": {"@id": "http://example.com/p", "@type": "http://www.w3.org/2001/XMLSchema#date"}},
      "@id": "http://example.com/s", "d": "2012-03-31"})",
                         R"(<http://example.com/s> <http://example.com/p> "2012-03-31"^^<http://www.w3.org/2001/XMLSchema#date> .)",
                         "http://example.com/");
}

TEST_CASE("test deduplication keeps terms that are only value equal") {
    parse_test_helpers::parser_test_positive(R"({
  "@context": {"d": {"@id": "http://example.com/p", "@type": "http://www.w3.org/2001/XMLSchema#double"}},
  "@id": "http://example.com/s",
  "d": 1,
  "http://example.com/p": 1
})",
                                             R"(<http://example.com/s> <http://example.com/p> "1.0E0"^^<http://www.w3.org/2001/XMLSchema#double> .
<http://example.com/s> <http://example.com/p> "1"^^<http://www.w3.org/2001/XMLSchema#integer> .)",
                                             "http://example.com/", ParsingFlag::JsonLd, ParsingFlag::NQuads, nullptr, true);
}

/**
 * Output of parse_with_remote_documents. Each string holds one entry per line.
 */
struct ParseWithRemotesResult {
    std::string quads;      // the parsed quads in n-quads syntax
    std::string errors;     // the messages of the parsing errors
    std::string requested;  // the urls passed to request_url, in the order of the calls
    size_t quad_count = 0;
    std::optional<ParsingError::Type> error_type;  // of the first error
};

/**
 * Parses the json-ld document `doc` with the base IRI `base` and the loader `request_url`.
 * The urls passed to `request_url` are recorded in `requested`.
 */
ParseWithRemotesResult parse_with_request_url(std::string doc, std::string_view base, decltype(ParsingState::request_url) request_url) {
    ParseWithRemotesResult r;
    IStreamQuadIterator::state_type state{};
    state.iri_factory.set_base(base);
    state.request_url = [&](std::string_view url) {
        r.requested += std::format("{}\n", url);
        return request_url(url);
    };
    std::stringstream json{std::move(doc)};
    for (IStreamQuadIterator it{json, ParsingFlag::JsonLd, &state}; it != std::default_sentinel; ++it) {
        if (it->has_value()) {
            r.quads += std::format("{}\n", static_cast<std::string>(it->value()));
            ++r.quad_count;
        } else {
            r.errors += std::format("{}\n", it->error().message);
            if (!r.error_type.has_value()) {
                r.error_type = it->error().error_type;
            }
        }
    }
    return r;
}
/**
 * Parses the json-ld document doc with the base IRI base. request_url answers from docs,
 * any other url gets the error "not found".
 */
ParseWithRemotesResult parse_with_remote_documents(std::string doc, std::string_view base, std::map<std::string, std::string, std::less<>> const &docs) {
    return parse_with_request_url(std::move(doc), base, [&](std::string_view url) -> std::expected<ParsingState::RequestResult, std::string> {
        auto it = docs.find(url);
        if (it == docs.end()) {
            return std::unexpected{std::string{"not found"}};
        }
        return ParsingState::RequestResult{ParsingState::JsonLdData{it->second}, std::string{url}};
    });
}

TEST_CASE("remote contexts of sibling node objects do not add up to a context overflow") {
    // the limit on remote contexts applies to the processing of one context, not to the whole document.
    // every node object here loads its own remote context, so each processing loads only one.
    static constexpr size_t nodes = 102;
    std::map<std::string, std::string, std::less<>> docs;
    std::string doc = "[";
    for (size_t i = 0; i < nodes; ++i) {
        docs.emplace(std::format("http://ex/c{}", i), R"({"@context": {}})");
        doc += std::format(R"({}{{"@context": "http://ex/c{}", "@id": "http://ex/s{}", "http://ex/p": "v"}})", i == 0 ? "" : ", ", i, i);
    }
    doc += ']';

    auto const r = parse_with_remote_documents(std::move(doc), "http://ex/doc", docs);
    CHECK(r.errors == "");
    CHECK(r.quad_count == nodes);
}

TEST_CASE("remote contexts loaded by nested remote contexts add up to a context overflow") {
    // every chain of remote contexts here is short, but processing the one context of the document
    // loads 1 + 11 + 11 * 11 = 133 remote contexts
    static constexpr size_t fan_out = 11;
    std::map<std::string, std::string, std::less<>> docs;
    std::string top = R"({"@context": [)";
    for (size_t i = 0; i < fan_out; ++i) {
        std::string mid = R"({"@context": [)";
        for (size_t j = 0; j < fan_out; ++j) {
            docs.emplace(std::format("http://ex/c{}_{}", i, j), R"({"@context": {}})");
            mid += std::format(R"({}"http://ex/c{}_{}")", j == 0 ? "" : ", ", i, j);
        }
        mid += "]}";
        docs.emplace(std::format("http://ex/c{}", i), std::move(mid));
        top += std::format(R"({}"http://ex/c{}")", i == 0 ? "" : ", ", i);
    }
    top += "]}";
    docs.emplace("http://ex/top", std::move(top));

    auto const r = parse_with_remote_documents(R"({"@context": "http://ex/top", "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", docs);
    CHECK(r.errors == "context overflow\n");
    CHECK(r.error_type == ParsingError::Type::LimitExceeded);
}

TEST_CASE("relative urls in a remote context resolve against the url of that context") {
    // http://ex/dir/ctx.jsonld and http://ex/ot/sub1.jsonld have the same length
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/dir/ctx.jsonld", R"({"@context": ["../ot/sub1.jsonld", "sub3.jsonld"]})"},
        {"http://ex/ot/sub1.jsonld", R"({"@context": {}})"},
        {"http://ex/dir/sub3.jsonld", R"({"@context": {}})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": "dir/ctx.jsonld", "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", docs);
    // both entries of ctx.jsonld resolve against http://ex/dir/ctx.jsonld, also after sub1.jsonld was loaded
    CHECK(r.requested == "http://ex/dir/ctx.jsonld\nhttp://ex/ot/sub1.jsonld\nhttp://ex/dir/sub3.jsonld\n");
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/p> \"v\" .\n");
}

TEST_CASE("@propagate false in a remote context does not reach nested node objects") {
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/ctx.jsonld", R"({"@context": {"@propagate": false, "t": "http://ex/t"}})"},
    };
    // the nested node object uses the context from before the remote context, which does not define t
    auto const r = parse_with_remote_documents(R"({"@context": "http://ex/ctx.jsonld", "@id": "http://ex/s", "t": {"@id": "http://ex/o", "t": "v"}})", "http://ex/doc", docs);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/t> <http://ex/o> .\n");
}

TEST_CASE("@base in a remote context is ignored") {
    // a remote context cannot change the base IRI
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/ctx.jsonld", R"({"@context": {"@base": "http://other.example/"}})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": "http://ex/ctx.jsonld", "@id": "s", "http://ex/p": "v"})", "http://doc.example/", docs);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://doc.example/s> <http://ex/p> \"v\" .\n");
}

TEST_CASE("a term defined on demand loads its remote scoped context") {
    // A uses B before the definition of B, so B gets defined while A is defined
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/ctx.jsonld", R"({"@context": {}})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": {"A": {"@id": "B:x"}, "B": {"@id": "http://ex/b/", "@prefix": true, "@context": "http://ex/ctx.jsonld"}},
      "@id": "http://ex/s", "B": {"@id": "http://ex/o"}})",
                                               "http://ex/doc", docs);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/b/> <http://ex/o> .\n");
}

TEST_CASE("a remote context document without @context is an invalid remote context") {
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/ctx.jsonld", R"({"foo": 1})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": "http://ex/ctx.jsonld", "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", docs);
    CHECK(r.quads == "");
    CHECK(r.errors == "invalid remote context\n");
    CHECK(r.error_type == ParsingError::Type::RemoteContext);
}

TEST_CASE("an imported context that is not a map is an invalid remote context") {
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/imp.jsonld", R"({"@context": ["x"]})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": {"@version": 1.1, "@import": "http://ex/imp.jsonld"}, "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", docs);
    CHECK(r.quads == "");
    CHECK(r.errors == "invalid remote context\n");
    CHECK(r.error_type == ParsingError::Type::RemoteContext);
}

TEST_CASE("an invalid scoped context before a remote context is reported") {
    // the scoped context of a is checked at the end of the whole @context, the remote context after it does not change that
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/r.jsonld", R"({"@context": {}})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": [{"a": {"@id": "http://ex/a", "@context": {"@vocab": 5}}}, "http://ex/r.jsonld"], "http://ex/p": "x"})", "http://ex/doc", docs);
    CHECK(r.quads == "");
    CAPTURE(r.errors);
    CHECK(r.errors.starts_with("invalid scoped context"));
}

TEST_CASE("a protected term that is defined on demand may be redefined with the same definition") {
    // s uses t before the second definition of t, so t gets defined while s is defined.
    // both definitions of t are the same, so the redefinition of the protected term is allowed.
    jsonld_test_positive(R"({"@context": [
        {"s": "http://ex/s", "t": {"@id": "http://ex/t", "@protected": true, "@context": {"@vocab": "http://ex/v/"}}},
        {"s": {"@id": "t"}, "t": {"@id": "http://ex/t", "@protected": true, "@context": {"@vocab": "http://ex/v/"}}}
      ], "s": "x"})",
                         R"(_:b0 <http://ex/t> "x" .)",
                         "http://example.org/");
}

TEST_CASE("an exception from request_url becomes a parsing error") {
    auto r = parse_with_request_url(R"({"@context": "http://ex/ctx.jsonld", "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", [](std::string_view) -> std::expected<ParsingState::RequestResult, std::string> {
        throw std::runtime_error{"timeout"};
    });
    CHECK(r.quad_count == 0);
    CHECK(r.errors == "loading remote context failed timeout\n");
    CHECK(r.error_type == ParsingError::Type::RemoteContext);
}

TEST_CASE("a read error of the input stream is reported as io error") {
    parse_test_helpers::FailingReader reader{R"({"@id": "http://ex/s", "http://ex/p": "v"})"};
    std::string errors;
    for (auto it = reader.iter(ParsingFlag::JsonLd); it != std::default_sentinel; ++it) {
        REQUIRE_FALSE(it->has_value());
        errors += std::format("{}\n", it->error());
    }
    CHECK(errors == "0:0(io error): reading the input failed\n");
}

TEST_CASE("a reader that returns 0 without setting a flag ends the input") {
    parse_test_helpers::FailingReader reader{R"({"@id": "http://ex/s", "http://ex/p": "v"})", false};
    std::string errors;
    for (auto it = reader.iter(ParsingFlag::JsonLd); it != std::default_sentinel; ++it) {
        REQUIRE_FALSE(it->has_value());
        errors += std::format("{}\n", it->error().error_type);
    }
    // the truncated document is a syntax error, not an io error
    CHECK(errors == "bad syntax\n");
}

TEST_CASE("disabled remote context & import") {
    parse_test_helpers::parser_test_negative(remote_test_file_to_str("c031-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tc031", nullptr, ParsingFlag::JsonLd);
    parse_test_helpers::parser_test_negative(remote_test_file_to_str("so05-in.jsonld"), "https://w3c.github.io/json-ld-streaming/tests/tso05", nullptr, ParsingFlag::JsonLd);
}

TEST_CASE("a prefix term defined on demand is parsed with the base url of the document") {
    // A uses the prefix B before the definition of B, so B gets defined while A is defined.
    // the scoped context of B is a relative url, it resolves against the base url of the document
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/ctx.jsonld", R"({"@context": {}})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": {"A": {"@id": "B:x"}, "B": {"@id": "http://ex/b/", "@prefix": true, "@context": "ctx.jsonld"}},
      "@id": "http://ex/s", "B": {"@id": "http://ex/o"}})",
                                               "http://ex/doc", docs);
    CHECK(r.requested == "http://ex/ctx.jsonld\n");
    CAPTURE(r.errors);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/b/> <http://ex/o> .\n");

    // s uses the prefix t before the second definition of t, so t gets defined while s is defined.
    // both definitions of t are the same, so the redefinition of the protected term is allowed
    jsonld_test_positive(R"({"@context": [
        {"s": "http://ex/s", "t": {"@id": "http://ex/t/", "@prefix": true, "@protected": true, "@context": {"@vocab": "http://ex/v/"}}},
        {"s": {"@id": "t:x"}, "t": {"@id": "http://ex/t/", "@prefix": true, "@protected": true, "@context": {"@vocab": "http://ex/v/"}}}
      ], "s": "v"})",
                         R"(_:b0 <http://ex/t/x> "v" .)",
                         "http://example.org/");
}

TEST_CASE("@propagate false in a remote context falls back to the earlier entries of the context array") {
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/ctx.jsonld", R"({"@context": {"@propagate": false, "t": "http://ex/t"}})"},
    };
    // the nested node object uses the context from before the remote context,
    // that is the context of the first array entry, which defines a
    auto const r = parse_with_remote_documents(R"({"@context": [{"a": "http://ex/a"}, "http://ex/ctx.jsonld"],
      "@id": "http://ex/s", "a": {"@id": "http://ex/o", "a": "v"}})",
                                               "http://ex/doc", docs);
    CAPTURE(r.errors);
    CAPTURE(r.quads);
    CHECK(r.errors == "");
    CHECK(r.quad_count == 2);
    CHECK(r.quads.contains("<http://ex/s> <http://ex/a> <http://ex/o> .\n"));
    CHECK(r.quads.contains("<http://ex/o> <http://ex/a> \"v\" .\n"));
}

TEST_CASE("two node objects that import the same context request it only once") {
    auto r = parse_with_request_url(R"([{"@context": {"@version": 1.1, "@import": "imp.jsonld"}, "@id": "http://ex/s1", "http://ex/p": "v"},
       {"@context": {"@version": 1.1, "@import": "imp.jsonld"}, "@id": "http://ex/s2", "http://ex/p": "v"}])",
    "http://ex/dir/doc", [&](std::string_view url) -> std::expected<ParsingState::RequestResult, std::string> {
        std::string const requested{url};
        // every IRIFactory resolves into the same thread local buffer
        IRIFactory f{"http://ex/dir/"};
        (void) f.from_maybe_relative_as_string("some/much/longer/relative/path/xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
        if (!requested.ends_with("imp.jsonld")) {
            return std::unexpected{std::format("unexpected url {}", requested)};
        }
        return ParsingState::RequestResult{ParsingState::JsonLdData{R"({"@context": {"t": "http://ex/t"}})"}, requested};
    });

    CHECK(r.requested == "http://ex/dir/imp.jsonld\n");
    CHECK(r.quad_count == 2);
}

TEST_CASE("an absolute @import url is loaded without a base url") {
    // request_url answers with a relative final_url, so the remote context has no valid base url.
    // the @import in it is absolute, so it is loaded anyway
    auto const loader = [](std::string_view url) -> std::expected<ParsingState::RequestResult, std::string> {
        if (url == "http://ex/ctx.jsonld") {
            return ParsingState::RequestResult{ParsingState::JsonLdData{R"({"@context": {"@version": 1.1, "@import": "http://ex/imp.jsonld"}})"}, "ctx.jsonld"};
        }
        if (url == "http://ex/imp.jsonld") {
            return ParsingState::RequestResult{ParsingState::JsonLdData{R"({"@context": {"t": "http://ex/t"}})"}, std::string{url}};
        }
        return std::unexpected{std::format("unexpected url {}", url)};
    };
    auto const r = parse_with_request_url(R"({"@context": "http://ex/ctx.jsonld", "@id": "http://ex/s", "t": "v"})", "http://ex/doc", loader);
    CHECK(r.requested == "http://ex/ctx.jsonld\nhttp://ex/imp.jsonld\n");
    CAPTURE(r.errors);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/t> \"v\" .\n");
}

TEST_CASE("a scoped context before a remote context is validated against the complete context") {
    // the scoped context of a uses the term b, which the third array entry defines.
    // the remote context in between does not make the check happen earlier
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/r.jsonld", R"({"@context": {}})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": [{"a": {"@id": "http://ex/a", "@context": {"x": {"@id": "http://ex/x", "@type": "b"}}}}, "http://ex/r.jsonld", {"b": "http://ex/b"}],
      "@id": "http://ex/s", "a": {"x": "v"}})",
                                               "http://ex/doc", docs);
    CAPTURE(r.errors);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/a> _:bn_0 .\n_:bn_0 <http://ex/x> \"v\"^^<http://ex/b> .\n");
}

TEST_CASE("a null scoped context that does not propagate keeps the previous context") {
    // the type scoped context of T is null and does not propagate,
    // so the nested node object uses the context from before T
    auto const r = parse_with_remote_documents(R"({"@context": {"T": {"@id": "http://ex/T", "@context": null}, "p": "http://ex/p"},
      "@id": "http://ex/s", "@type": "T", "http://ex/q": {"@id": "http://ex/o", "p": "v"}})",
                                               "http://ex/doc", {});
    CAPTURE(r.errors);
    CAPTURE(r.quads);
    CHECK(r.errors == "");
    CHECK(r.quad_count == 3);
    CHECK(r.quads.contains("<http://ex/o> <http://ex/p> \"v\" .\n"));

    // the same for a null entry at the start of a scoped context array:
    // a is defined after the null entry, so the nested node object does not know it
    auto const r2 = parse_with_remote_documents(R"({"@context": {"T": {"@id": "http://ex/T", "@context": [null, {"a": "http://ex/a"}]}},
      "@id": "http://ex/s", "@type": "T", "a": {"@id": "http://ex/o", "a": "v"}})",
                                                "http://ex/doc", {});
    CAPTURE(r2.errors);
    CAPTURE(r2.quads);
    CHECK(r2.errors == "");
    CHECK(!r2.quads.contains("<http://ex/o> <http://ex/a> \"v\" .\n"));
}

TEST_CASE("an absolute remote context url that is no valid iri is rejected") {
    // the url contains a space, it is not requested
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex ample/ctx.jsonld", R"({"@context": {}})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": "http://ex ample/ctx.jsonld", "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", docs);
    CHECK(r.requested == "");
    CHECK(r.errors == "loading document failed\n");
    CHECK(r.quads == "");
}

TEST_CASE("a remote context that is no valid json stops the parsing") {
    // the document has three node objects, the second one loads a broken remote context.
    // that is a parsing error for the second node object, and parsing stops there, so the third one produces no quads
    static constexpr std::string_view remote = R"([{"@id": "http://ex/s1", "http://ex/p": "v1"},
      {"@context": "http://ex/bad.jsonld", "@id": "http://ex/s2", "http://ex/p": "v2"},
      {"@id": "http://ex/s3", "http://ex/p": "v3"}])";
    static constexpr std::string_view imported = R"([{"@id": "http://ex/s1", "http://ex/p": "v1"},
      {"@context": {"@version": 1.1, "@import": "http://ex/bad.jsonld"}, "@id": "http://ex/s2", "http://ex/p": "v2"},
      {"@id": "http://ex/s3", "http://ex/p": "v3"}])";
    static constexpr std::string_view expected_quads = "<http://ex/s1> <http://ex/p> \"v1\" .\n";

    SUBCASE("an empty body") {
        std::map<std::string, std::string, std::less<>> const docs{{"http://ex/bad.jsonld", ""}};
        auto const r = parse_with_remote_documents(std::string{remote}, "http://ex/doc", docs);
        CAPTURE(r.errors);
        CHECK(std::ranges::count(r.errors, '\n') == 1);
        CHECK(r.errors.starts_with("loading remote context failed"));
        CHECK(r.error_type == ParsingError::Type::RemoteContext);
        CHECK(r.quads == expected_quads);
    }
    SUBCASE("a truncated body") {
        std::map<std::string, std::string, std::less<>> const docs{{"http://ex/bad.jsonld", R"({"@context": {"a": "http://ex/)"}};
        auto const r = parse_with_remote_documents(std::string{remote}, "http://ex/doc", docs);
        CAPTURE(r.errors);
        CHECK(std::ranges::count(r.errors, '\n') == 1);
        CHECK(r.errors.starts_with("loading remote context failed"));
        CHECK(r.quads == expected_quads);
    }
    SUBCASE("an empty body behind @import") {
        std::map<std::string, std::string, std::less<>> const docs{{"http://ex/bad.jsonld", ""}};
        auto const r = parse_with_remote_documents(std::string{imported}, "http://ex/doc", docs);
        CAPTURE(r.errors);
        CHECK(std::ranges::count(r.errors, '\n') == 1);
        CHECK(r.errors.starts_with("loading remote context failed"));
        CHECK(r.quads == expected_quads);
    }
    SUBCASE("a body with an error that simdjson finds only when it reads the value") {
        // an invalid escape, a lone surrogate and a missing comma pass the first check of simdjson (stage 1)
        std::vector<std::string> const bodies{
            R"({"@context": {"t": "http://ex/\q"}})",
            R"({"@context": ["\ud800"]})",
            R"({"@context": "\q"})",
            R"({"@context": [{"a": "http://ex/a"} {"b": "http://ex/b"}]})",
            R"({"@context": {"a": "http://ex/a" "b": "http://ex/b"}})",
            R"({"@context": {"t": "\ud800"}})",
            R"({"@context": {"a": {"@id": "http://ex/a", "@context": {"t": "\q"}}}})",
        };
        for (auto const &body : bodies) {
            for (bool const behind_import : {false, true}) {
                CAPTURE(body);
                CAPTURE(behind_import);
                std::map<std::string, std::string, std::less<>> const docs{{"http://ex/bad.jsonld", body}};
                auto const r = parse_with_remote_documents(std::string{behind_import ? imported : remote}, "http://ex/doc", docs);
                CAPTURE(r.errors);
                CHECK(std::ranges::count(r.errors, '\n') == 1);
                CHECK(r.errors.starts_with("loading remote context failed"));
                CHECK(r.quads == expected_quads);
            }
        }
    }
}

TEST_CASE("context load redirect applies base") {
    auto r = parse_with_request_url(R"({
    "@context": "http://foo/bar.jsonld",
    "a": {
        "@id": "http://foo/obj"
    },
    "@id": "http://foo/sub"
})",
                                    "http://ex/doc",
                                    [&](std::string_view url) -> std::expected<ParsingState::RequestResult, std::string> {
                                        if (url == "http://foo/bar.jsonld") {
                                            return ParsingState::RequestResult{ParsingState::JsonLdData{R"({"@context": "bar.jsonld"})"}, "http://bar/foo.jsonld"};
                                        }
                                        if (url == "http://bar/bar.jsonld") {
                                            return ParsingState::RequestResult{ParsingState::JsonLdData{R"({"@context": "bar2.jsonld"})"}, ""};
                                        }
                                        if (url == "http://bar/bar2.jsonld") {
                                            return ParsingState::RequestResult{ParsingState::JsonLdData{R"({"@context": {"a": "http://bar/bar"}})"}, ""};
                                        }
                                        return std::unexpected{std::format("unexpected url {}", url)};
                                    });

    CHECK(r.requested == "http://foo/bar.jsonld\nhttp://bar/bar.jsonld\nhttp://bar/bar2.jsonld\n");
    CHECK(r.quad_count == 1);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://foo/sub> <http://bar/bar> <http://foo/obj> .\n");
}

TEST_CASE("a context loaded through a redirect is not requested again under its final url") {
    // http://ex/ctx redirects to http://ex/ctx.jsonld, so the second array entry is already in the cache
    auto const loader = [](std::string_view url) -> std::expected<ParsingState::RequestResult, std::string> {
        if (url == "http://ex/ctx" || url == "http://ex/ctx.jsonld") {
            return ParsingState::RequestResult{ParsingState::JsonLdData{R"({"@context": {"t": "http://ex/t"}})"}, "http://ex/ctx.jsonld"};
        }
        return std::unexpected{std::format("unexpected url {}", url)};
    };
    auto const r = parse_with_request_url(R"({"@context": ["http://ex/ctx", "http://ex/ctx.jsonld"], "@id": "http://ex/s", "t": "v"})", "http://ex/doc", loader);
    CHECK(r.requested == "http://ex/ctx\n");
    CAPTURE(r.errors);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/t> \"v\" .\n");
}

TEST_CASE("a response that is no json-ld is followed through its alternate link header") {
    // schema.org answers https://schema.org/ with html and this link header, the context is behind the link
    std::string link = R"(</docs/jsonldcontext.jsonld>; rel="alternate"; type="application/ld+json")";
    auto const loader = [&link](std::string_view url) -> std::expected<ParsingState::RequestResult, std::string> {
        if (url == "https://schema.org/") {
            return ParsingState::RequestResult{ParsingState::OtherData{{link}}, std::string{url}};
        }
        if (url == "https://schema.org/docs/jsonldcontext.jsonld") {
            return ParsingState::RequestResult{ParsingState::JsonLdData{R"({"@context": {"schema": "https://schema.org/", "name": {"@id": "schema:name"}}})"}, std::string{url}};
        }
        if (url == "http://ex/html") {
            return ParsingState::RequestResult{ParsingState::OtherData{{R"(</style.css>; rel="stylesheet")"}}, std::string{url}};
        }
        return std::unexpected{std::format("unexpected url {}", url)};
    };
    SUBCASE("the relative link resolves against the requested url, the second node object hits the cache") {
        auto const r = parse_with_request_url(R"([{"@context": "https://schema.org/", "@id": "http://ex/s", "name": "v"},
                                                  {"@context": "https://schema.org/", "@id": "http://ex/s2", "name": "w"}])", "http://ex/doc", loader);
        CHECK(r.requested == "https://schema.org/\nhttps://schema.org/docs/jsonldcontext.jsonld\n");
        CAPTURE(r.errors);
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <https://schema.org/name> \"v\" .\n<http://ex/s2> <https://schema.org/name> \"w\" .\n");
    }
    SUBCASE("unknown link parameters are ignored") {
        link = R"(</docs/jsonldcontext.jsonld>; foo="42"; rel="alternate"; type="application/ld+json")";
        auto const r = parse_with_request_url(R"({"@context": "https://schema.org/", "@id": "http://ex/s", "name": "v"})", "http://ex/doc", loader);
        CAPTURE(r.errors);
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <https://schema.org/name> \"v\" .\n");
    }
    SUBCASE("link parameter values may be unquoted") {
        link = R"(</docs/jsonldcontext.jsonld>; rel=alternate; type="application/ld+json")";
        auto const r = parse_with_request_url(R"({"@context": "https://schema.org/", "@id": "http://ex/s", "name": "v"})", "http://ex/doc", loader);
        CAPTURE(r.errors);
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <https://schema.org/name> \"v\" .\n");
    }
    SUBCASE("an alternate link that points at itself ends with an error") {
        auto const r = parse_with_request_url(R"({"@context": "http://ex/loop", "@id": "http://ex/s", "name": "v"})", "http://ex/doc", [](std::string_view url) -> std::expected<ParsingState::RequestResult, std::string> {
            return ParsingState::RequestResult{ParsingState::OtherData{{"<loop>; rel=alternate; type=application/ld+json"}}, std::string{url}};
        });
        CHECK(r.errors.contains("too many alternate links"));
        CHECK(r.quad_count == 0);
    }
    SUBCASE("without an alternate link the context fails to load") {
        auto const r = parse_with_request_url(R"({"@context": "http://ex/html", "@id": "http://ex/s", "name": "v"})", "http://ex/doc", loader);
        CHECK(r.requested == "http://ex/html\n");
        CHECK(r.errors.contains("not json-ld"));
        CHECK(r.quad_count == 0);
    }
}

TEST_CASE("a null context that propagates also applies to nested node objects") {
    // only a null context that does not propagate keeps the previous context.
    // so the nested node objects here do not fall back to the context from before the null
    SUBCASE("an embedded null after a property scoped context that does not propagate") {
        auto const r = parse_with_remote_documents(R"({"@context": {"a": "http://ex/a", "p": {"@id": "http://ex/p", "@context": {"@propagate": false}}},
      "@id": "http://ex/s", "p": {"@id": "http://ex/o", "@context": null, "http://ex/q": {"@id": "http://ex/o2", "a": "v"}}})",
                                                   "http://ex/doc",
                                                   {});
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/p> <http://ex/o> .\n<http://ex/o> <http://ex/q> <http://ex/o2> .\n");
    }
    SUBCASE("a property scoped null inside a type scoped context") {
        auto const r = parse_with_remote_documents(R"({"@context": {"r": "http://ex/r", "T": {"@id": "http://ex/T", "@context": {"p": {"@id": "http://ex/p", "@context": null}}}},
      "@id": "http://ex/s", "@type": "T", "p": {"@id": "http://ex/o", "http://ex/z": {"@id": "http://ex/o2", "r": "w"}}})",
                                                   "http://ex/doc",
                                                   {});
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n<http://ex/s> <http://ex/p> <http://ex/o> .\n<http://ex/o> <http://ex/z> <http://ex/o2> .\n");
    }
    SUBCASE("a null after a remote context that does not propagate") {
        std::map<std::string, std::string, std::less<>> const docs{
            {"http://ex/r.jsonld", R"({"@context": {"@propagate": false}})"},
        };
        auto const r = parse_with_remote_documents(R"({"@context": [{"p": "http://ex/p"}, "http://ex/r.jsonld", null],
      "@id": "http://ex/s", "p": "top", "http://ex/q": {"@id": "http://ex/o", "p": "v"}})",
                                                   "http://ex/doc",
                                                   docs);
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/q> <http://ex/o> .\n");
    }
}

TEST_CASE("an invalid remote context in a context array stops the context processing") {
    // the error of the remote context is the result of the whole context,
    // the entries after the remote context are not processed
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/bad.jsonld", R"({"foo": 1})"},
        {"http://ex/ok.jsonld", R"({"@context": {"a": "http://ex/a"}})"},
    };
    SUBCASE("followed by null") {
        auto const r = parse_with_remote_documents(R"({"@context": ["http://ex/bad.jsonld", null], "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", docs);
        CHECK(r.quads == "");
        CHECK(r.errors == "invalid remote context\n");
    }
    SUBCASE("an error in the remote context followed by null") {
        std::map<std::string, std::string, std::less<>> const version_docs{
            {"http://ex/bad.jsonld", R"({"@context": {"@version": 2}})"},
        };
        auto const r = parse_with_remote_documents(R"({"@context": ["http://ex/bad.jsonld", null], "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", version_docs);
        CHECK(r.quads == "");
        CHECK(r.errors == "invalid @version value\n");
    }
    SUBCASE("followed by a map") {
        auto const r = parse_with_remote_documents(R"({"@context": ["http://ex/bad.jsonld", {"a": "http://ex/a"}], "@id": "http://ex/s", "a": "v"})", "http://ex/doc", docs);
        CHECK(r.quads == "");
        CHECK(r.errors == "invalid remote context\n");
    }
    SUBCASE("followed by a remote context") {
        auto const r = parse_with_remote_documents(R"({"@context": ["http://ex/bad.jsonld", "http://ex/ok.jsonld"], "@id": "http://ex/s", "a": "v"})", "http://ex/doc", docs);
        CHECK(r.requested == "http://ex/bad.jsonld\n");
        CHECK(r.quads == "");
        CHECK(r.errors == "invalid remote context\n");
    }
}

TEST_CASE("@base after a remote context in the same context array is applied") {
    // only a remote context itself cannot change the base IRI
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/ctx.jsonld", R"({"@context": {}})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": ["http://ex/ctx.jsonld", {"@base": "http://other.example/"}], "@id": "s", "http://ex/p": "v"})", "http://doc.example/", docs);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://other.example/s> <http://ex/p> \"v\" .\n");
}

TEST_CASE("@base in a remote context after a nested remote context is ignored") {
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/ctx.jsonld", R"({"@context": ["http://ex/inner.jsonld", {"@base": "http://other.example/"}]})"},
        {"http://ex/inner.jsonld", R"({"@context": {}})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": "http://ex/ctx.jsonld", "@id": "s", "http://ex/p": "v"})", "http://doc.example/", docs);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://doc.example/s> <http://ex/p> \"v\" .\n");
}

TEST_CASE("protected applies regardless of term order") {
    std::map<std::string, std::string, std::less<>> const docs{};

    SUBCASE("A first") {
        auto const r = parse_with_remote_documents(R"({"@context": [{"@protected": true, "A": "B:x", "B": "http://ex/b/"}, {"B": "http://evil/"}], "@id": "http://ex/s", "B:y": "v"})", "http://doc.example/", docs);

        CHECK(r.errors == "protected term redefinition\n");
    }
    SUBCASE("B first") {
        auto const r = parse_with_remote_documents(R"({"@context": [{"@protected": true, "B": "http://ex/b/", "A": "B:x"}, {"B": "http://evil/"}], "@id": "http://ex/s", "B:y": "v"})", "http://doc.example/", docs);

        CHECK(r.errors == "protected term redefinition\n");
    }
    SUBCASE("B defined on demand by @vocab") {
        // @vocab is expanded before the terms, so B gets defined while expanding it and has to be protected as well
        auto const r = parse_with_remote_documents(R"({"@context": [{"@protected": true, "@vocab": "B:", "B": "http://ex/b/"}, {"B": "http://evil/"}], "@id": "http://ex/s", "B:y": "v"})", "http://doc.example/", docs);

        CHECK(r.errors == "protected term redefinition\n");
    }
}

TEST_CASE("a term in a chain of remote contexts may use its own remote context as scoped context") {
    // `A` loads `B`, and the term `t` of `B` has `B` as scoped context. `B` is in the list of remote
    // contexts where `t` is defined, so the check of the scoped context does not process `B` again.
    // the complete context has no `@vocab`, so the term `x` of `B` would have no IRI mapping there
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/A.jsonld", R"({"@context": "B.jsonld"})"},
        {"http://ex/B.jsonld", R"({"@context": {"t": {"@id": "http://ex/t", "@context": "B.jsonld"}, "x": {"@type": "@id"}}})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": [{"@vocab": "http://ex/v/"}, "http://ex/A.jsonld", {"@vocab": null}], "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", docs);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/p> \"v\" .\n");
}

TEST_CASE("the first error ends the parse") {
    // there is no document for http://ex/dead.jsonld, so the node object that names it fails.
    // the parse ends with that error: no quad from the rest of the document, and no second request
    std::map<std::string, std::string, std::less<>> const docs{};
    std::vector<std::string> const inputs{
        // a node object as property value
        R"({"@id": "http://ex/s", "http://ex/a": {"@context": "http://ex/dead.jsonld", "@id": "http://ex/o"}, "http://ex/b": "v"})",
        // two property values with the same dead context
        R"({"@id": "http://ex/s", "http://ex/a": {"@context": "http://ex/dead.jsonld", "@id": "http://ex/o1"}, "http://ex/b": {"@context": "http://ex/dead.jsonld", "@id": "http://ex/o2"}})",
        // a list element
        R"({"@id": "http://ex/s", "http://ex/l": {"@list": [{"@context": "http://ex/dead.jsonld"}, "b"]}})",
        // the first node object of a top-level array
        R"([{"@id": "http://ex/s", "http://ex/a": {"@context": "http://ex/dead.jsonld", "@id": "http://ex/o"}, "http://ex/b": "v"}, {"@id": "http://ex/s2", "http://ex/p": "v2"}])",
        // a @set value
        R"({"@id": "http://ex/s", "http://ex/a": {"@set": [{"@context": "http://ex/dead.jsonld", "@id": "http://ex/o"}, "x"]}})",
        // an @included node object
        R"({"@id": "http://ex/s", "@included": {"@context": "http://ex/dead.jsonld", "@id": "http://ex/o"}, "http://ex/b": "v"})",
    };
    for (auto const &input : inputs) {
        CAPTURE(input);
        auto const r = parse_with_remote_documents(input, "http://ex/doc", docs);
        CHECK(r.errors == "loading remote context failed not found\n");
        CHECK(r.error_type == ParsingError::Type::RemoteContext);
        CHECK(r.quads == "");
        CHECK(r.requested == "http://ex/dead.jsonld\n");
    }
}

TEST_CASE("a nested node object that falls back to the context before a remote context does not check its scoped contexts again") {
    // http://ex/r.jsonld does not propagate, so the nested node object uses the context of the first array entry.
    // the scoped context of t needs @vocab, and the nested node object removes @vocab.
    // the scoped context of t is checked once, with the context of the document
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/r.jsonld", R"({"@context": {"@propagate": false, "a": "http://ex/a"}})"},
    };
    SUBCASE("embedded context") {
        auto const r = parse_with_remote_documents(R"({"@context": [{"@vocab": "http://ex/v/", "t": {"@id": "http://ex/t", "@context": {"q": "y"}}}, "http://ex/r.jsonld"],
      "@id": "http://ex/s", "http://ex/p": {"@context": {"@vocab": null}, "@id": "http://ex/o", "http://ex/z": "v"}})",
                                                   "http://ex/doc", docs);
        CAPTURE(r.errors);
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/p> <http://ex/o> .\n<http://ex/o> <http://ex/z> \"v\" .\n");
    }
    SUBCASE("type-scoped context") {
        auto const r = parse_with_remote_documents(R"({"@context": [{"@vocab": "http://ex/v/", "t": {"@id": "http://ex/t", "@context": {"q": "y"}}, "T": {"@id": "http://ex/T", "@context": {"@vocab": null}}}, "http://ex/r.jsonld"],
      "@id": "http://ex/s", "http://ex/p": {"@id": "http://ex/o", "@type": "T", "http://ex/z": "v"}})",
                                                   "http://ex/doc", docs);
        CAPTURE(r.errors);
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/p> <http://ex/o> .\n<http://ex/o> <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n<http://ex/o> <http://ex/z> \"v\" .\n");
    }
}

TEST_CASE("the check of a scoped context from a remote context ignores @base") {
    // t is defined in the remote context http://ex/R. the check of its scoped context runs at the end of the
    // context processing with http://ex/R as remote context, so 5.7 skips @base and the invalid @base is no error.
    // the document does not use t. a use of t processes the scoped context without remote contexts, and that
    // fails with "invalid base IRI"
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/R", R"({"@context": {"t": {"@id": "http://ex/t", "@context": {"@base": 5}}}})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": "http://ex/R", "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", docs);
    CAPTURE(r.errors);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/p> \"v\" .\n");
}

// simdjson checks its depth limit only with SIMDJSON_DEVELOPMENT_CHECKS (debug builds), as an assert that aborts
#if SIMDJSON_DEVELOPMENT_CHECKS
static constexpr bool simdjson_asserts_depth_limit = true;
#else
static constexpr bool simdjson_asserts_depth_limit = false;
#endif

TEST_CASE("a remote context nested too deep is an error") {
    // deep enough to overflow the stack if the check of the body had no depth bound
    static constexpr size_t depth = 1'000'000;
    std::map<std::string, std::string, std::less<>> const docs{{"http://ex/deep.jsonld", std::format(R"({{"@context": {{}}, "x": {}{}}})", std::string(depth, '['), std::string(depth, ']'))}};
    // the parse runs inside the subcases, doctest cannot report a crash after the end of a subcase
    auto const check = [&](std::string doc) {
        auto const r = parse_with_remote_documents(std::move(doc), "http://ex/doc", docs);
        CAPTURE(r.errors);
        CHECK(std::ranges::count(r.errors, '\n') == 1);
        CHECK(r.errors.starts_with("stack limit"));
        CHECK(r.error_type == ParsingError::Type::LimitExceeded);
        CHECK(r.quad_count == 0);
    };
    SUBCASE("as remote context") {
        check(R"({"@context": "http://ex/deep.jsonld", "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("behind @import") {
        check(R"({"@context": {"@version": 1.1, "@import": "http://ex/deep.jsonld"}, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
}

TEST_CASE("terms after a remote context in the same context array may use it as scoped context") {
    // `http://ex/R` is in the list of remote contexts when the terms are defined,
    // the scoped contexts differ, because equal scoped contexts are checked only once.
    // 101 checks that each process `http://ex/R` again would end with a context overflow
    static constexpr size_t terms = 101;
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/R", R"({"@context": {"a": "http://ex/a"}})"},
    };
    std::string ctx;
    for (size_t i = 0; i < terms; ++i) {
        ctx += std::format(R"({}"t{}": {{"@id": "http://ex/t{}", "@context": ["http://ex/R", {{"@vocab": "http://ex/v{}/"}}]}})", i == 0 ? "" : ", ", i, i, i);
    }
    auto const r = parse_with_remote_documents(std::format(R"({{"@context": ["http://ex/R", {{{}}}], "@id": "http://ex/s", "http://ex/p": "v"}})", ctx), "http://ex/doc", docs);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/p> \"v\" .\n");
    CHECK(r.requested == "http://ex/R\n");
}

TEST_CASE("a term after a remote context in the same context array does not process it again as scoped context") {
    // the complete context has no `@vocab`, so the term `x` of `B` would have no IRI mapping there.
    // `B` is in the list of remote contexts when `u` is defined, so the check of the scoped context of `u` skips it
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/B.jsonld", R"({"@context": {"x": {"@type": "@id"}}})"},
    };
    auto const r = parse_with_remote_documents(R"({"@context": [{"@vocab": "http://ex/v/"}, "http://ex/B.jsonld", {"@vocab": null, "u": {"@id": "http://ex/u", "@context": "http://ex/B.jsonld"}}],
      "@id": "http://ex/s", "http://ex/p": "v"})",
                                               "http://ex/doc", docs);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/p> \"v\" .\n");
}

TEST_CASE("terms with the same remote scoped context do not add up to a context overflow") {
    static constexpr size_t terms = 102;
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/S", R"({"@context": {}})"},
    };
    std::string ctx;
    for (size_t i = 0; i < terms; ++i) {
        ctx += std::format(R"({}"t{}": {{"@id": "http://ex/t{}", "@context": "http://ex/S"}})", i == 0 ? "" : ", ", i, i);
    }
    auto const r = parse_with_remote_documents(std::format(R"({{"@context": {{{}}}, "@id": "http://ex/s", "http://ex/p": "v"}})", ctx), "http://ex/doc", docs);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/p> \"v\" .\n");
    CHECK(r.requested == "http://ex/S\n");
}

TEST_CASE("a remote context with an integer above 64 bits outside @context is loaded") {
    // only @context is read from a remote context document, so the number after it does not matter.
    // a main document with such a number is accepted, too
    std::map<std::string, std::string, std::less<>> const docs{
        {"http://ex/ctx.jsonld", R"({"@context": {"t": "http://ex/t"}, "http://ex/n": 123456789012345678901234567890})"},
    };
    SUBCASE("as remote context") {
        auto const r = parse_with_remote_documents(R"({"@context": "http://ex/ctx.jsonld", "@id": "http://ex/s", "t": "v"})", "http://ex/doc", docs);
        CAPTURE(r.errors);
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/t> \"v\" .\n");
    }
    SUBCASE("behind @import") {
        auto const r = parse_with_remote_documents(R"({"@context": {"@version": 1.1, "@import": "http://ex/ctx.jsonld"}, "@id": "http://ex/s", "t": "v"})", "http://ex/doc", docs);
        CAPTURE(r.errors);
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/t> \"v\" .\n");
    }
}

TEST_CASE("a property scoped context may redefine a protected term that its @vocab uses") {
    // the scoped context of p is processed with override protected, so it may redefine the protected term B.
    // B gets defined while @vocab is expanded, so that definition needs override protected, too
    std::map<std::string, std::string, std::less<>> const docs{};
    auto const r = parse_with_remote_documents(R"({"@context": {"@protected": true, "B": "http://ex/b/", "p": {"@id": "http://ex/p", "@context": {"@vocab": "B:", "B": "http://other/"}}},
      "@id": "http://ex/s", "p": {"@id": "http://ex/o", "B:x": "v"}})",
                                               "http://ex/doc", docs);
    CAPTURE(r.errors);
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/p> <http://ex/o> .\n<http://ex/o> <http://other/x> \"v\" .\n");
}

TEST_CASE("a remote context that includes itself ends with stack limit") {
    // remote_context_size_limit is too large to be reached, so the stack limit has to stop the recursion
    IStreamQuadIterator::state_type state{};
    state.iri_factory.set_base("http://ex/doc");
    state.remote_context_size_limit = 100000;
    state.request_url = [](std::string_view url) -> std::expected<ParsingState::RequestResult, std::string> {
        return ParsingState::RequestResult{ParsingState::JsonLdData{R"({"@context": "http://ex/self"})"}, std::string{url}};
    };
    std::stringstream json{R"({"@context": "http://ex/self", "@id": "http://ex/s", "http://ex/p": "v"})"};
    size_t quad_count = 0;
    std::string errors;
    for (IStreamQuadIterator it{json, ParsingFlag::JsonLd, &state}; it != std::default_sentinel; ++it) {
        if (it->has_value()) {
            ++quad_count;
        } else {
            errors += std::format("{}\n", it->error());
        }
    }
    CHECK(quad_count == 0);
    CHECK(errors == "0:0(limit exceeded): stack limit\n");
}

TEST_CASE("the parse continues on the stack of the thread that calls next") {
    // the constructor of IStreamQuadIterator parses the first two node objects.
    // the third one is parsed by the first ++it, in the other thread
    std::stringstream json{R"([{"@id": "http://ex/s1", "http://ex/p": "v1"}, {"@id": "http://ex/s2", "http://ex/p": "v2"}, {"@id": "http://ex/s3", "http://ex/p": "v3"}])"};
    IStreamQuadIterator::state_type state{};
    IStreamQuadIterator it{json, ParsingFlag::JsonLd, &state};
    std::string quads;
    std::string errors;
    std::thread consumer{[&] {
        for (; it != std::default_sentinel; ++it) {
            if (it->has_value()) {
                quads += std::format("{}\n", static_cast<std::string>(it->value()));
            } else {
                errors += std::format("{}\n", it->error().message);
            }
        }
    }};
    consumer.join();
    CHECK(errors == "");
    CHECK(quads == "<http://ex/s1> <http://ex/p> \"v1\" .\n<http://ex/s2> <http://ex/p> \"v2\" .\n<http://ex/s3> <http://ex/p> \"v3\" .\n");
}

TEST_CASE("a term defined through a chain of compact IRIs") {
    // t0 is "t1:", t1 is "t2:" and so on, so the definition of t0 needs the one of t1, which needs the one of t2, ...
    static constexpr size_t chain = 25;
    std::string ctx = "{";
    for (size_t i = 0; i < chain; ++i) {
        ctx += std::format(R"("t{}": "t{}:", )", i, i + 1);
    }
    ctx += std::format(R"("t{}": "http://ex/"}})", chain);
    auto const r = parse_with_remote_documents(std::format(R"({{"@context": {}, "@id": "http://ex/s", "t0:p": "v"}})", ctx), "http://ex/doc", {});
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/p> \"v\" .\n");
}

TEST_CASE("a remote context document that is no map is an invalid remote context") {
    // 5.2.5 and 5.6.6: the body is valid json, but there is no map at the top level
    for (std::string const body : {R"([{"@context": {}}])", R"("x")", "1"}) {
        for (bool const behind_import : {false, true}) {
            CAPTURE(body);
            CAPTURE(behind_import);
            std::map<std::string, std::string, std::less<>> const docs{{"http://ex/ctx.jsonld", body}};
            auto const r = parse_with_remote_documents(behind_import ? R"({"@context": {"@version": 1.1, "@import": "http://ex/ctx.jsonld"}, "@id": "http://ex/s", "http://ex/p": "v"})"
                                                                     : R"({"@context": "http://ex/ctx.jsonld", "@id": "http://ex/s", "http://ex/p": "v"})",
                                                       "http://ex/doc", docs);
            CHECK(r.quads == "");
            CHECK(r.errors == "invalid remote context\n");
        }
    }
}

TEST_CASE("an empty node object as a value") {
    // expand_level has already read an empty object. The iterator is then behind the } and one level up,
    // so converting the element to an object again must not happen.
    SUBCASE("as the value of a property") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {}})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n",
                             "http://ex/doc");
    }
    SUBCASE("as a list item") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@list": [{}]}})",
                             "<http://ex/s> <http://ex/p> _:l0 .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#first> _:b0 .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#rest> <http://www.w3.org/1999/02/22-rdf-syntax-ns#nil> .\n",
                             "http://ex/doc");
    }
    SUBCASE("as an element of an array value") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": [{}, "v"]})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "<http://ex/s> <http://ex/p> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("at the end of a chain of nested node objects") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"http://ex/p": {"http://ex/p": {}}}})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/p> _:b1 .\n"
                             "_:b1 <http://ex/p> _:b2 .\n",
                             "http://ex/doc");
    }
    // the following subcases have a property after the empty object, to check that parsing continues correctly
    SUBCASE("wrapped in @set") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@set": {}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("as the value of a property in @reverse") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "@reverse": {"http://ex/p": {}}, "http://ex/z": "z"})",
                             "_:b0 <http://ex/p> <http://ex/s> .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("as the value of a reverse term") {
        jsonld_test_positive(R"({"@context": {"p": {"@reverse": "http://ex/p"}}, "@id": "http://ex/s", "p": {}, "http://ex/z": "z"})",
                             "_:b0 <http://ex/p> <http://ex/s> .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in an id map") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@container": "@id"}}, "@id": "http://ex/s", "p": {"http://ex/o": {}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in a type map") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@container": "@type"}}, "@id": "http://ex/s", "p": {"http://ex/T": {}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in an index map") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@container": "@index"}}, "@id": "http://ex/s", "p": {"a": {}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in a property-valued index map") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@container": "@index", "@index": "http://ex/idx"}}, "@id": "http://ex/s", "p": {"a": {}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/idx> \"a\" .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("as the value of a list container term") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@container": "@list"}}, "@id": "http://ex/s", "p": {}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:l0 .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#first> _:b0 .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#rest> <http://www.w3.org/1999/02/22-rdf-syntax-ns#nil> .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("as the value of a graph container term") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@container": "@graph"}}, "@id": "http://ex/s", "p": {}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:g0 .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in a graph index map") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@container": ["@graph", "@index"]}}, "@id": "http://ex/s", "p": {"a": {}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:g0 .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("as a property value in @nest") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "@nest": {"http://ex/p": {}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("as an element of a top level array") {
        jsonld_test_positive(R"([{}, {"@id": "http://ex/s", "http://ex/p": "v"}])",
                             "<http://ex/s> <http://ex/p> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("as the value of @graph") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "@graph": {}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("as the value of a @json term") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@type": "@json"}}, "@id": "http://ex/s", "p": {}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> \"{}\"^^<http://www.w3.org/1999/02/22-rdf-syntax-ns#JSON> .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("a node object that only contains keys that are dropped") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"foo": "bar"}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("a node object that only contains @context") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@context": {}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("a node object wrapped in @set") {
    // expanding {"@set": x} results in the expansion of x, so the paths of its entries are relative to x, not to the map containing @set
    SUBCASE("as the value of a property") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@set": {"http://ex/q": "v"}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/q> \"v\" .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("with an @id") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@set": {"@id": "http://ex/o", "http://ex/q": "v"}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n"
                             "<http://ex/o> <http://ex/q> \"v\" .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("with an @id and a nested node object") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@set": {"@id": "http://ex/o", "http://ex/q": {"@id": "http://ex/x"}}}})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n"
                             "<http://ex/o> <http://ex/q> <http://ex/x> .\n",
                             "http://ex/doc");
    }
    SUBCASE("with an @id and a nested node object, followed by another property") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@set": {"@id": "http://ex/o", "http://ex/q": {"@id": "http://ex/x"}}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n"
                             "<http://ex/o> <http://ex/q> <http://ex/x> .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("with an alias of @set") {
        jsonld_test_positive(R"({"@context": {"set": "@set"}, "@id": "http://ex/s", "http://ex/p": {"set": {"http://ex/q": "v"}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/q> \"v\" .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("nested in another @set") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@set": {"@set": {"http://ex/q": "v"}}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/q> \"v\" .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("as a list item") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@list": [{"@set": {"http://ex/q": "v"}}]}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:l0 .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#first> _:b0 .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#rest> <http://www.w3.org/1999/02/22-rdf-syntax-ns#nil> .\n"
                             "_:b0 <http://ex/q> \"v\" .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in an id map") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@container": "@id"}}, "@id": "http://ex/s", "p": {"http://ex/o": {"@set": {"http://ex/q": "v"}}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n"
                             "<http://ex/o> <http://ex/q> \"v\" .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in a type map") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@container": "@type"}}, "@id": "http://ex/s", "p": {"http://ex/T": {"@set": {"http://ex/q": "v"}}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n"
                             "_:b0 <http://ex/q> \"v\" .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("a reverse term that another term uses before its own definition") {
    SUBCASE("reverse term defined after the term that uses it") {
        jsonld_test_positive(R"({"@context": {"A": {"@id": "B"}, "B": {"@reverse": "http://ex/r"}}, "@id": "http://ex/s", "A": {"@id": "http://ex/o"}})",
                             "<http://ex/s> <http://ex/r> <http://ex/o> .\n",
                             "http://ex/doc");
    }
    SUBCASE("reverse term defined before the term that uses it") {
        jsonld_test_positive(R"({"@context": {"B": {"@reverse": "http://ex/r"}, "A": {"@id": "B"}}, "@id": "http://ex/s", "A": {"@id": "http://ex/o"}})",
                             "<http://ex/s> <http://ex/r> <http://ex/o> .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("a term with a keyword-like @reverse that another term uses before its own definition") {
    // B's definition returns at 13.4 without being finished, so A's use of B is a cyclic IRI mapping
    auto r = parse_with_remote_documents(R"({"@context": {"@vocab": "http://ex/v#", "A": {"@id": "B"}, "B": {"@reverse": "@ignoreMe"}}, "@id": "http://ex/s", "A": {"@id": "http://ex/o"}, "http://ex/z": "z"})",
                                         "http://ex/doc", {});
    CHECK(r.quad_count == 0);
    CHECK(r.errors == "cyclic IRI mapping\n");
    CHECK(r.error_type == ParsingError::Type::BadSyntax);
}

TEST_CASE("a term with a keyword-like @reverse value does not break a later context") {
    // B has no term definition. Each context definition gets its own map `defined` (5.12),
    // so a later context does not visit B again and B is no cyclic IRI mapping there.
    SUBCASE("the next context of a context array") {
        jsonld_test_positive(R"({"@context": [{"B": {"@reverse": "@ignoreMe"}}, {"C": "http://ex/c"}], "@id": "http://ex/s", "C": "v"})",
                             "<http://ex/s> <http://ex/c> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("the context of a nested node object") {
        jsonld_test_positive(R"({"@context": {"B": {"@reverse": "@ignoreMe"}}, "@id": "http://ex/s", "http://ex/p": {"@context": {"C": "http://ex/c"}, "@id": "http://ex/o", "C": "v"}})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n"
                             "<http://ex/o> <http://ex/c> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("the scoped context of a term in the same context") {
        jsonld_test_positive(R"({"@context": {"B": {"@reverse": "@ignoreMe"}, "C": {"@id": "http://ex/c", "@context": {}}}, "@id": "http://ex/s", "C": "v"})",
                             "<http://ex/s> <http://ex/c> \"v\" .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("a reverse term that is needed by another term before its own definition") {
    // the definition of the reverse term has to be iterated to its end, the iterator is shared with the definition that needs it
    SUBCASE("in @reverse") {
        jsonld_test_positive(R"({"@context": {"A": {"@reverse": "B"}, "B": {"@reverse": "http://ex/r"}}, "@id": "http://ex/s", "A": {"@id": "http://ex/o"}, "http://ex/z": "z"})",
                             "<http://ex/o> <http://ex/r> <http://ex/s> .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in @type") {
        jsonld_test_positive(R"({"@context": {"A": {"@id": "http://ex/a", "@type": "B"}, "B": {"@reverse": "http://ex/T"}}, "@id": "http://ex/s", "A": "v", "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/a> \"v\"^^<http://ex/T> .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in @index") {
        jsonld_test_positive(R"({"@context": {"A": {"@id": "http://ex/a", "@container": "@index", "@index": "B"}, "B": {"@reverse": "http://ex/i"}}, "@id": "http://ex/s", "A": {"x": {"@id": "http://ex/o"}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/a> <http://ex/o> .\n"
                             "<http://ex/o> <http://ex/i> \"x\" .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("as the prefix of a compact IRI term") {
        jsonld_test_positive(R"({"@context": {"B:x": {"@type": "@id"}, "B": {"@reverse": "http://ex/r/"}}, "@id": "http://ex/s", "B:x": "http://ex/o", "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/r/x> <http://ex/o> .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("as the prefix of a compact IRI in @id") {
        // B is no prefix (no simple term), so B:x stays an absolute IRI
        jsonld_test_positive(R"({"@context": {"A": {"@id": "B:x"}, "B": {"@reverse": "http://ex/r/"}}, "@id": "http://ex/s", "A": {"@id": "http://ex/o"}, "http://ex/z": "z"})",
                             "<http://ex/s> <B:x> <http://ex/o> .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in @vocab") {
        jsonld_test_positive(R"({"@context": {"@vocab": "B", "B": {"@reverse": "http://ex/v#"}, "C": {"@id": "http://ex/c"}}, "@id": "http://ex/s", "x": "y", "C": "c"})",
                             "<http://ex/s> <http://ex/v#x> \"y\" .\n"
                             "<http://ex/s> <http://ex/c> \"c\" .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("a reverse term that is needed by another term before its own definition in a remote context") {
    std::map<std::string, std::string, std::less<>> const docs{
            {"http://ex/ctx.jsonld", R"({"@context": {"A": {"@id": "B"}, "B": {"@reverse": "http://ex/r"}, "C": {"@id": "http://ex/c"}}})"},
    };
    SUBCASE("as context") {
        auto const r = parse_with_remote_documents(R"({"@context": "http://ex/ctx.jsonld", "@id": "http://ex/s", "A": {"@id": "http://ex/o"}, "C": "c"})", "http://ex/doc", docs);
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/r> <http://ex/o> .\n<http://ex/s> <http://ex/c> \"c\" .\n");
    }
    SUBCASE("as @import") {
        auto const r = parse_with_remote_documents(R"({"@context": {"@version": 1.1, "@import": "http://ex/ctx.jsonld", "D": {"@id": "http://ex/d"}}, "@id": "http://ex/s", "A": {"@id": "http://ex/o"}, "C": "c", "D": "d"})", "http://ex/doc", docs);
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/r> <http://ex/o> .\n<http://ex/s> <http://ex/c> \"c\" .\n<http://ex/s> <http://ex/d> \"d\" .\n");
    }
}

TEST_CASE("a broken json atom is reported as broken json, not as a bare simdjson type error") {
    // simdjson on-demand only validates an atom (true, false, null) when it is read.
    // reading it with a type check gives INCORRECT_TYPE, which does not tell the user that the json is malformed.
    auto const check = [](std::string doc) {
        auto const r = parse_with_request_url(std::move(doc), "http://ex/doc", [](std::string_view) -> std::expected<ParsingState::RequestResult, std::string> {
            return std::unexpected{std::string{"not found"}};
        });
        CAPTURE(r.errors);
        CHECK(r.quad_count == 0);
        CHECK(r.error_type == ParsingError::Type::BadSyntax);
        CHECK_FALSE(r.errors.contains("INCORRECT_TYPE"));
        CHECK(r.errors != "");
    };
    SUBCASE("in @vocab") {
        check(R"({"@context": {"@vocab": nul}, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("in @base") {
        check(R"({"@context": {"@base": nul}, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("as term definition") {
        check(R"({"@context": {"p": nul}, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("as @context") {
        check(R"({"@context": nul, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("in a @context array") {
        check(R"({"@context": [nul], "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("in a @context array after a context") {
        check(R"({"@context": [{"@vocab": "http://ex/"}, nul], "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("as @id") {
        check(R"({"@id": nul, "http://ex/p": "v"})");
    }
    SUBCASE("as value") {
        check(R"({"@id": "http://ex/s", "http://ex/p": tru})");
    }
    SUBCASE("as @container of a reverse term") {
        check(R"({"@context": {"r": {"@reverse": "http://ex/r", "@container": nul}}, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("as json literal") {
        check(R"({"@context": {"j": {"@id": "http://ex/j", "@type": "@json"}}, "@id": "http://ex/s", "j": nul})");
    }
    SUBCASE("as array element") {
        check(R"({"@id": "http://ex/s", "http://ex/p": [nul]})");
    }
    SUBCASE("as @value") {
        check(R"({"@id": "http://ex/s", "http://ex/p": {"@value": nul}})");
    }
    SUBCASE("as null value") {
        check(R"({"@id": "http://ex/s", "http://ex/p": nul})");
    }
}

TEST_CASE("broken json in the expansion is not reported as an invalid term definition") {
    // the broken json is in a value of the node object, not in a term definition
    auto const check = [](std::string doc) {
        auto const r = parse_with_remote_documents(std::move(doc), "http://ex/doc", {});
        CAPTURE(r.errors);
        CHECK(r.error_type == ParsingError::Type::BadSyntax);
        CHECK(r.errors.contains("broken json"));
        CHECK_FALSE(r.errors.contains("term definition"));
    };
    SUBCASE("in a term that is dropped") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v", "x": @})");
    }
    SUBCASE("in a @list without an active property") {
        check(R"([{"@id": "http://ex/s", "http://ex/p": "v"}, {"@list": [@]}])");
    }
    SUBCASE("in a keyword that is not used in a node object") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v", "@version": @})");
    }
    SUBCASE("in a json literal") {
        check(R"({"@context": {"j": {"@id": "http://ex/j", "@type": "@json"}}, "@id": "http://ex/s", "j": {"a": @}})");
    }
}

TEST_CASE("a broken json atom in an unused value or a json literal is reported as broken json") {
    // simdjson gives INCORRECT_TYPE for a broken atom, which does not tell the user that the json is malformed
    auto const check = [](std::string doc) {
        auto const r = parse_with_remote_documents(std::move(doc), "http://ex/doc", {});
        CAPTURE(r.errors);
        CHECK(r.error_type == ParsingError::Type::BadSyntax);
        CHECK(r.errors != "");
        CHECK_FALSE(r.errors.contains("INCORRECT_TYPE"));
    };
    SUBCASE("null in a term that is dropped") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v", "x": nul})");
    }
    SUBCASE("true in a term that is dropped") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v", "x": tru})");
    }
    SUBCASE("false in a term that is dropped") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v", "x": fals})");
    }
    SUBCASE("in a json literal") {
        check(R"({"@context": {"j": {"@id": "http://ex/j", "@type": "@json"}}, "@id": "http://ex/s", "j": {"a": nul}})");
    }
    SUBCASE("in a reverse term definition") {
        check(R"({"@context": {"r": {"@reverse": "http://ex/r", "@language": nul}}, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
}

TEST_CASE("a @type array with an element that is no string is an invalid type value") {
    SUBCASE("a number") {
        auto const r = parse_with_remote_documents(R"({"@id": "http://ex/s", "@type": ["http://ex/T", 1], "http://ex/p": "v"})", "http://ex/doc", {});
        CHECK(r.errors == "invalid type value\n");
        CHECK(r.quad_count == 0);
    }
    SUBCASE("a broken atom") {
        auto const r = parse_with_remote_documents(R"({"@id": "http://ex/s", "@type": [nul], "http://ex/p": "v"})", "http://ex/doc", {});
        CAPTURE(r.errors);
        CHECK(r.error_type == ParsingError::Type::BadSyntax);
        CHECK_FALSE(r.errors.contains("INCORRECT_TYPE"));
        CHECK(r.quad_count == 0);
    }
}

TEST_CASE("a token that starts no json value is broken json, even in an entry the parser does not read") {
    // simdjson on-demand skips an unread value without validating it, so `"x": @` is not noticed.
    auto const check = [](std::string doc) {
        auto const r = parse_with_request_url(std::move(doc), "http://ex/doc", [](std::string_view) -> std::expected<ParsingState::RequestResult, std::string> {
            return std::unexpected{std::string{"not found"}};
        });
        CAPTURE(r.quads);
        CAPTURE(r.errors);
        CHECK(r.error_type == ParsingError::Type::BadSyntax);
        CHECK(r.errors != "");
    };
    SUBCASE("a term that is dropped, before the used entries") {
        check(R"({"x": @, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("a term that is dropped, between the used entries") {
        check(R"({"@id": "http://ex/s", "x": @, "http://ex/p": "v"})");
    }
    SUBCASE("a term that is dropped, after the used entries") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v", "x": @})");
    }
    SUBCASE("a term that is mapped to null") {
        check(R"({"@context": {"x": null}, "@id": "http://ex/s", "http://ex/p": "v", "x": @})");
    }
    SUBCASE("a keyword-like key") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v", "@x": @})");
    }
    SUBCASE("in a nested node object") {
        check(R"({"@id": "http://ex/s", "http://ex/p": {"@id": "http://ex/o", "x": @}})");
    }
    SUBCASE("in an array of a dropped term") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v", "x": [@]})");
    }
    SUBCASE("in an object of a dropped term") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v", "x": {"y": @}})");
    }
    SUBCASE("in a @list without an active property") {
        check(R"([{"@id": "http://ex/s", "http://ex/p": "v"}, {"@list": [@]}])");
    }
    SUBCASE("a keyword that is not used in a node object") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v", "@version": @})");
    }
    SUBCASE("in a node object with an @id that expands to nothing") {
        check(R"([{"@id": "http://ex/s", "http://ex/p": "v"}, {"@id": "@x", "http://ex/p": @}])");
    }
    SUBCASE("in a json literal") {
        check(R"({"@context": {"j": {"@id": "http://ex/j", "@type": "@json"}}, "@id": "http://ex/s", "http://ex/p": "v", "j": {"a": @}})");
    }
    SUBCASE("in a reverse term definition") {
        check(R"({"@context": {"r": {"@reverse": "http://ex/r", "@language": @}}, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("in a reverse term definition with a keyword-like @reverse") {
        check(R"({"@context": {"r": {"@reverse": "@x", "@container": @}}, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("in a scoped context of an unused term") {
        check(R"({"@context": {"t": {"@id": "http://ex/t", "@context": [{"@vocab": "http://ex/"}, @]}}, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("after the document") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v"} @)");
    }
    SUBCASE("after the document, before a }") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v"} @ })");
    }
    SUBCASE("a second node object after the document") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v"} {"@id": "http://ex/t", "http://ex/p": "w"})");
    }
}

TEST_CASE("a long IRI in a reverse term of a context that has its own json parser") {
    // a scoped context, a remote context and an imported context each have their own simdjson parser.
    // a scoped context gets a new parser on its definition and on every use during expansion.
    // the string buffer of this parser has space for only one copy of the strings in the context.
    // a second read of a long value writes past the end of the buffer.
    std::string const iri = "http://ex/" + std::string(200000, 'a');
    std::string const reverse_term = R"({"r": {"@reverse": ")" + iri + R"("}})";
    SUBCASE("@reverse in a property-scoped context, used on a value") {
        auto const r = parse_with_remote_documents(R"({"@context": {"t": {"@id": "http://ex/t", "@context": )" + reverse_term + R"(}}, "@id": "http://ex/s", "t": "v"})", "http://ex/doc", {});
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/t> \"v\" .\n");
    }
    SUBCASE("@reverse in a property-scoped context, used on a node object") {
        auto const r = parse_with_remote_documents(R"({"@context": {"t": {"@id": "http://ex/t", "@context": )" + reverse_term + R"(}}, "@id": "http://ex/s", "t": {"@id": "http://ex/o"}})", "http://ex/doc", {});
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/t> <http://ex/o> .\n");
    }
    SUBCASE("@reverse in a type-scoped context") {
        auto const r = parse_with_remote_documents(R"({"@context": {"T": {"@id": "http://ex/T", "@context": )" + reverse_term + R"(}}, "@id": "http://ex/s", "@type": "T"})", "http://ex/doc", {});
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n");
    }
    SUBCASE("@reverse in the scoped context of a type map index") {
        auto const r = parse_with_remote_documents(R"({"@context": {"@version": 1.1, "m": {"@id": "http://ex/m", "@container": "@type"}, "T": {"@id": "http://ex/T", "@context": )" + reverse_term + R"(}}, "@id": "http://ex/s", "m": {"T": {"@id": "http://ex/o"}}})", "http://ex/doc", {});
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/m> <http://ex/o> .\n<http://ex/o> <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n");
    }
    SUBCASE("@reverse in a scoped context") {
        auto const r = parse_with_remote_documents(R"({"@context": {"t": {"@id": "http://ex/t", "@context": )" + reverse_term + R"(}}, "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", {});
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/p> \"v\" .\n");
    }
    SUBCASE("@type in a reverse term of a scoped context") {
        auto const r = parse_with_remote_documents(R"({"@context": {"t": {"@id": "http://ex/t", "@context": {"r": {"@type": ")" + iri + R"(", "@reverse": "http://ex/r"}}}}, "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", {});
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/p> \"v\" .\n");
    }
    SUBCASE("@reverse in a remote context") {
        std::map<std::string, std::string, std::less<>> const docs{{"http://ex/ctx.jsonld", R"({"@context": )" + reverse_term + "}"}};
        auto const r = parse_with_remote_documents(R"({"@context": "http://ex/ctx.jsonld", "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", docs);
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/p> \"v\" .\n");
    }
    SUBCASE("@reverse in an imported context") {
        std::map<std::string, std::string, std::less<>> const docs{{"http://ex/imp.jsonld", R"({"@context": )" + reverse_term + "}"}};
        auto const r = parse_with_remote_documents(R"({"@context": {"@version": 1.1, "@import": "http://ex/imp.jsonld"}, "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc", docs);
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/p> \"v\" .\n");
    }
}

TEST_CASE("a node object with an @id that expands to nothing and a graph container with many values") {
    // all values of a graph container have the same path. a check of each value reads the whole container again,
    // and the string buffer of simdjson has space for only a few reads of each value.
    auto const doc = [](std::string_view container, std::string_view key_prefix) {
        std::string d = std::format(R"({{"@context": {{"g": {{"@id": "http://ex/g", "@container": {}}}}}, "@id": "@x", "g": {{)", container);
        std::string const value(1000, 'a');
        for (size_t i = 0; i < 64; ++i) {
            d += std::format(R"({}"{}{}": {{"http://ex/p": "{}"}})", i == 0 ? "" : ", ", key_prefix, i, value);
        }
        return d + "}}";
    };
    SUBCASE("graph index map") {
        jsonld_test_positive(doc(R"(["@graph", "@index"])", "i"), "", "http://ex/doc");
    }
    SUBCASE("graph id map") {
        jsonld_test_positive(doc(R"(["@graph", "@id"])", "http://ex/i"), "", "http://ex/doc");
    }
}

TEST_CASE("broken json in a duplicate key of a node object with an @id that expands to nothing") {
    // the two values of a duplicate key have the same path. a node object that is not dropped reads both values.
    auto const check = [](std::string doc) {
        auto const r = parse_with_remote_documents(std::move(doc), "http://ex/doc", {});
        CAPTURE(r.quads);
        CAPTURE(r.errors);
        CHECK(r.error_type == ParsingError::Type::BadSyntax);
        CHECK(r.errors.contains("broken json"));
    };
    SUBCASE("a broken atom in the second value") {
        check(R"([{"@id": "@x", "http://ex/p": "v", "http://ex/p": tru}, {"@id": "http://ex/s", "http://ex/q": "w"}])");
    }
    SUBCASE("a broken atom in an array in the second value") {
        check(R"([{"@id": "@x", "http://ex/p": "v", "http://ex/p": [tru]}, {"@id": "http://ex/s", "http://ex/q": "w"}])");
    }
}

TEST_CASE("duplicate keys in an object below the node object") {
    // in a nested object, a path finds only the first key with a given name. so parse reads the value of the first key
    // one time for each duplicate key, and each read writes the strings of that value into the string buffer of simdjson again.
    // the duplicate keys of the node object itself are found one after the other, so the flat document is the reference.
    std::string const iri = "http://ex/" + std::string(10000, 'a');
    auto const properties = [&](std::string_view key, std::string_view duplicate_value) {
        std::string d = std::format(R"("{}": {{"@id": "http://ex/o", "{}": "v"}})", key, iri);
        for (size_t i = 0; i < 10; ++i) {
            d += std::format(R"(, "{}": {})", key, duplicate_value);
        }
        return d;
    };
    SUBCASE("@nest") {
        auto const nested = parse_with_remote_documents(std::format(R"({{"@id": "http://ex/s", "@nest": {{{}}}}})", properties("http://ex/p", "1")), "http://ex/doc", {});
        auto const flat = parse_with_remote_documents(std::format(R"({{"@id": "http://ex/s", {}}})", properties("http://ex/p", "1")), "http://ex/doc", {});
        CHECK(nested.errors == flat.errors);
        CHECK(nested.quads == flat.quads);
    }
    SUBCASE("@reverse") {
        auto const nested = parse_with_remote_documents(std::format(R"({{"@id": "http://ex/s", "@reverse": {{{}}}}})", properties("http://ex/p", R"({"@id": "http://ex/x"})")), "http://ex/doc", {});
        auto const flat = parse_with_remote_documents(std::format(R"({{"@context": {{"r": {{"@reverse": "http://ex/p"}}}}, "@id": "http://ex/s", {}}})", properties("r", R"({"@id": "http://ex/x"})")), "http://ex/doc", {});
        CHECK(nested.errors == flat.errors);
        CHECK(nested.quads == flat.quads);
    }
}

TEST_CASE("an array in a nested @set") {
    // the expansion of {"@set": {"@set": [...]}} is the inner array. parse iterates this array from the current position of the iterator.
    SUBCASE("as the value of a property") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@set": {"@set": ["a", "b"]}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> \"a\" .\n"
                             "<http://ex/s> <http://ex/p> \"b\" .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("with a node object") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@set": {"@set": [{"@id": "http://ex/o"}]}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("at the top level") {
        jsonld_test_positive(R"({"@set": {"@set": [{"@id": "http://ex/s", "http://ex/p": "v"}]}})",
                             "<http://ex/s> <http://ex/p> \"v\" .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("an array wrapped in @set as a list item") {
    // the expansion of {"@set": [...]} is the array. step 5.2.3 of the expansion appends each item of this array to the list.
    SUBCASE("the only item of a @list") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@list": [{"@set": ["a", "b"]}]}})",
                             "<http://ex/s> <http://ex/p> _:l0 .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#first> \"a\" .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#rest> _:l1 .\n"
                             "_:l1 <http://www.w3.org/1999/02/22-rdf-syntax-ns#first> \"b\" .\n"
                             "_:l1 <http://www.w3.org/1999/02/22-rdf-syntax-ns#rest> <http://www.w3.org/1999/02/22-rdf-syntax-ns#nil> .\n",
                             "http://ex/doc");
    }
    SUBCASE("between other items of a @list") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@list": ["x", {"@set": ["a", "b"]}, "y"]}})",
                             "<http://ex/s> <http://ex/p> _:l0 .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#first> \"x\" .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#rest> _:l1 .\n"
                             "_:l1 <http://www.w3.org/1999/02/22-rdf-syntax-ns#first> \"a\" .\n"
                             "_:l1 <http://www.w3.org/1999/02/22-rdf-syntax-ns#rest> _:l2 .\n"
                             "_:l2 <http://www.w3.org/1999/02/22-rdf-syntax-ns#first> \"b\" .\n"
                             "_:l2 <http://www.w3.org/1999/02/22-rdf-syntax-ns#rest> _:l3 .\n"
                             "_:l3 <http://www.w3.org/1999/02/22-rdf-syntax-ns#first> \"y\" .\n"
                             "_:l3 <http://www.w3.org/1999/02/22-rdf-syntax-ns#rest> <http://www.w3.org/1999/02/22-rdf-syntax-ns#nil> .\n",
                             "http://ex/doc");
    }
    SUBCASE("with a null in the array") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@list": [{"@set": ["a", null]}]}})",
                             "<http://ex/s> <http://ex/p> _:l0 .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#first> \"a\" .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#rest> <http://www.w3.org/1999/02/22-rdf-syntax-ns#nil> .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("a property key with a json escape") {
    // the raw key of "http:\/\/ex\/p" keeps the escapes of the document, and simdjson finds a field by its raw key
    SUBCASE("in a node object with an @id that expands to nothing") {
        jsonld_test_positive(R"([{"@id": "@x", "http:\/\/ex\/p": "v"}, {"@id": "http://ex/s", "http://ex/q": "w"}])",
                             "<http://ex/s> <http://ex/q> \"w\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in a node object") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http:\/\/ex\/p": "v"})",
                             "<http://ex/s> <http://ex/p> \"v\" .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("an @context key with a json escape") {
    // the first character of the key is the json escape of "@". simdjson finds a field by its raw key, which keeps the escape.
    SUBCASE("in a node object") {
        jsonld_test_positive(R"({"\u0040context": {"@vocab": "http://ex/v/"}, "@id": "http://ex/s", "q": "v"})",
                             "<http://ex/s> <http://ex/v/q> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in a nested node object") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"\u0040context": {"@vocab": "http://ex/v/"}, "@id": "http://ex/o", "q": "v"}})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n"
                             "<http://ex/o> <http://ex/v/q> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("with an invalid local context") {
        jsonld_test_negative(R"({"\u0040context": 5, "@id": "http://ex/s", "http://ex/p": "v"})", "http://ex/doc");
    }
}

TEST_CASE("a term with a json escape in its key") {
    // a key of the document matches a term if the two keys are equal without their json escapes
    SUBCASE("a unicode escape in the context and in the document") {
        jsonld_test_positive(R"({"@context": {"caf\u00e9": "http://ex/cafe"}, "@id": "http://ex/s", "caf\u00e9": "v"})",
                             "<http://ex/s> <http://ex/cafe> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("an escaped slash in the context and in the document") {
        jsonld_test_positive(R"({"@context": {"http:\/\/ex\/p": {"@type": "@id"}}, "@id": "http://ex/s", "http:\/\/ex\/p": "http://ex/o"})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n",
                             "http://ex/doc");
    }
    SUBCASE("an escaped slash only in the context") {
        jsonld_test_positive(R"({"@context": {"http:\/\/ex\/p": {"@type": "@id"}}, "@id": "http://ex/s", "http://ex/p": "http://ex/o"})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("an @context next to @set applies to the @set value") {
    // step 13.4.12 of the expansion expands the @set value with the active context of step 9
    SUBCASE("a node object") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@context": {"@vocab": "http://ex/v/"}, "@set": {"q": "v"}}})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/v/q> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("an array of node objects") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@context": {"@vocab": "http://ex/v/"}, "@set": [{"q": "v"}]}})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/v/q> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("a node object with a term that the @context redefines") {
        jsonld_test_positive(R"({"@context": {"q": "http://other/q"}, "@id": "http://ex/s", "http://ex/p": {"@context": {"q": "http://ex/v/q"}, "@set": {"q": "v"}}})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/v/q> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("an array of strings") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@context": {"@language": "de"}, "@set": ["v", "w"]}})",
                             "<http://ex/s> <http://ex/p> \"v\"@de .\n"
                             "<http://ex/s> <http://ex/p> \"w\"@de .\n",
                             "http://ex/doc");
    }
    SUBCASE("a node object with a nested node object") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@context": {"@vocab": "http://ex/v/"}, "@set": {"q": {"r": "v"}}}})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/v/q> _:b1 .\n"
                             "_:b1 <http://ex/v/r> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("a node object with an index map") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@context": {"idx": {"@id": "http://ex/idx", "@container": "@index"}}, "@set": {"idx": {"a": {"http://ex/q": "v"}}}}})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/idx> _:b1 .\n"
                             "_:b1 <http://ex/q> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("a nested @set with an array of strings") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@context": {"@language": "de"}, "@set": {"@set": ["v", "w"]}}})",
                             "<http://ex/s> <http://ex/p> \"v\"@de .\n"
                             "<http://ex/s> <http://ex/p> \"w\"@de .\n",
                             "http://ex/doc");
    }
    SUBCASE("a nested @set with an array of node objects") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/p": {"@context": {"@vocab": "http://ex/v/"}, "@set": {"@set": [{"q": "v"}]}}})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/v/q> \"v\" .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("a type-scoped context does not apply to the value of @set or of a nested node object") {
    // step 7 of the expansion reverts the type-scoped context for a map without @value. the values in this map use the previous context.
    SUBCASE("a string value uses the type-scoped context") {
        jsonld_test_positive(R"({"@context": {"T": {"@id": "http://ex/T", "@context": {"@language": "de"}}}, "@id": "http://ex/s", "@type": "T", "http://ex/p": "v"})",
                             "<http://ex/s> <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n"
                             "<http://ex/s> <http://ex/p> \"v\"@de .\n",
                             "http://ex/doc");
    }
    SUBCASE("a string in @set") {
        jsonld_test_positive(R"({"@context": {"T": {"@id": "http://ex/T", "@context": {"@language": "de"}}}, "@id": "http://ex/s", "@type": "T", "http://ex/p": {"@set": "v"}})",
                             "<http://ex/s> <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n"
                             "<http://ex/s> <http://ex/p> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("an array of strings in @set") {
        jsonld_test_positive(R"({"@context": {"T": {"@id": "http://ex/T", "@context": {"@language": "de"}}}, "@id": "http://ex/s", "@type": "T", "http://ex/p": {"@set": ["v"]}})",
                             "<http://ex/s> <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n"
                             "<http://ex/s> <http://ex/p> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("a node object in @set") {
        jsonld_test_positive(R"({"@context": {"T": {"@id": "http://ex/T", "@context": {"@language": "de"}}}, "@id": "http://ex/s", "@type": "T", "http://ex/p": {"@set": {"http://ex/q": "v"}}})",
                             "<http://ex/s> <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n"
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/q> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("a nested node object") {
        jsonld_test_positive(R"({"@context": {"T": {"@id": "http://ex/T", "@context": {"@language": "de"}}}, "@id": "http://ex/s", "@type": "T", "http://ex/p": {"http://ex/q": "v"}})",
                             "<http://ex/s> <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n"
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/q> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("an array of strings in @list") {
        jsonld_test_positive(R"({"@context": {"T": {"@id": "http://ex/T", "@context": {"@language": "de"}}}, "@id": "http://ex/s", "@type": "T", "http://ex/p": {"@list": ["v"]}})",
                             "<http://ex/s> <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n"
                             "<http://ex/s> <http://ex/p> _:l0 .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#first> \"v\" .\n"
                             "_:l0 <http://www.w3.org/1999/02/22-rdf-syntax-ns#rest> <http://www.w3.org/1999/02/22-rdf-syntax-ns#nil> .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("the @set value of an index map entry is not expanded from a map") {
    // 13.8.3.7.2 expands the index value with from map = true, so step 7 keeps the type-scoped context of T.
    // 13.4.12 expands the @set value without from map, so step 7 reverts to the previous context.
    constexpr std::string_view ctx = R"("@context": {"q": "http://ex/outer/q", "T": {"@id": "http://ex/T", "@context": {"q": "http://ex/typed/q", "idx": {"@id": "http://ex/idx", "@container": "@index"}}}}, "@id": "http://ex/s", "@type": "T")";
    SUBCASE("without @set the type-scoped context applies") {
        jsonld_test_positive(std::format(R"({{{}, "idx": {{"a": {{"q": "v"}}}}}})", ctx),
                             "<http://ex/s> <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n"
                             "<http://ex/s> <http://ex/idx> _:b0 .\n"
                             "_:b0 <http://ex/typed/q> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("a node object") {
        jsonld_test_positive(std::format(R"({{{}, "idx": {{"a": {{"@set": {{"q": "v"}}}}}}}})", ctx),
                             "<http://ex/s> <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n"
                             "<http://ex/s> <http://ex/idx> _:b0 .\n"
                             "_:b0 <http://ex/outer/q> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("an array of node objects") {
        jsonld_test_positive(std::format(R"({{{}, "idx": {{"a": {{"@set": [{{"q": "v"}}]}}}}}})", ctx),
                             "<http://ex/s> <http://www.w3.org/1999/02/22-rdf-syntax-ns#type> <http://ex/T> .\n"
                             "<http://ex/s> <http://ex/idx> _:b0 .\n"
                             "_:b0 <http://ex/outer/q> \"v\" .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("a compact IRI term whose prefix has a keyword-like value") {
    // B is ignored, so B:x has no prefix term and maps to the IRI B:x (15.3).
    SUBCASE("@reverse, prefix after the term") {
        // B's definition returns at 13.4 without being finished, so visiting B again is a cyclic IRI mapping
        auto r = parse_with_remote_documents(R"({"@context": {"B:x": {"@type": "@id"}, "B": {"@reverse": "@ignoreMe"}}, "@id": "http://ex/s", "B:x": "http://ex/o"})",
                                             "http://ex/doc", {});
        CHECK(r.quad_count == 0);
        CHECK(r.errors == "cyclic IRI mapping\n");
        CHECK(r.error_type == ParsingError::Type::BadSyntax);
    }
    SUBCASE("@reverse, prefix before the term") {
        jsonld_test_positive(R"({"@context": {"B": {"@reverse": "@ignoreMe"}, "B:x": {"@type": "@id"}}, "@id": "http://ex/s", "B:x": "http://ex/o"})",
                             "<http://ex/s> <B:x> <http://ex/o> .\n",
                             "http://ex/doc");
    }
    SUBCASE("@id, prefix after the term") {
        jsonld_test_positive(R"({"@context": {"B:x": {"@type": "@id"}, "B": {"@id": "@ignoreMe"}}, "@id": "http://ex/s", "B:x": "http://ex/o"})",
                             "<http://ex/s> <B:x> <http://ex/o> .\n",
                             "http://ex/doc");
    }
    SUBCASE("string, prefix after the term") {
        jsonld_test_positive(R"({"@context": {"B:x": {"@type": "@id"}, "B": "@ignoreMe"}, "@id": "http://ex/s", "B:x": "http://ex/o"})",
                             "<http://ex/s> <B:x> <http://ex/o> .\n",
                             "http://ex/doc");
    }
    SUBCASE("string, prefix before the term") {
        jsonld_test_positive(R"({"@context": {"B": "@ignoreMe", "B:x": {"@type": "@id"}}, "@id": "http://ex/s", "B:x": "http://ex/o"})",
                             "<http://ex/s> <B:x> <http://ex/o> .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("an rdf:JSON literal of a string keeps the escapes of the document") {
    // the lexical form of an rdf:JSON literal is json, so the quote, the backslash and the newline in the string stay escaped
    SUBCASE("the value of a @json term") {
        jsonld_test_positive(R"({"@context": {"j": {"@id": "http://ex/j", "@type": "@json"}}, "@id": "http://ex/s", "j": "a\"b\\c\nd"})",
                             R"(<http://ex/s> <http://ex/j> "\"a\\\"b\\\\c\\nd\""^^<http://www.w3.org/1999/02/22-rdf-syntax-ns#JSON> .)" "\n",
                             "http://ex/doc");
    }
    SUBCASE("a value object with @type @json") {
        jsonld_test_positive(R"({"@id": "http://ex/s", "http://ex/j": {"@value": "a\"b", "@type": "@json"}})",
                             R"(<http://ex/s> <http://ex/j> "\"a\\\"b\""^^<http://www.w3.org/1999/02/22-rdf-syntax-ns#JSON> .)" "\n",
                             "http://ex/doc");
    }
}

TEST_CASE("an array wrapped in @set as a value of a map container") {
    // the expansion of {"@set": [...]} is the array. parse reads a value of a map container after the expansion of the whole node object
    SUBCASE("in an index map") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@container": "@index"}}, "@id": "http://ex/s", "p": {"a": {"@set": [{"@id": "http://ex/o"}, "v"]}}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n"
                             "<http://ex/s> <http://ex/p> \"v\" .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in an index map, as one of the values of an index") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@container": "@index"}}, "@id": "http://ex/s", "p": {"a": [{"@set": [{"@id": "http://ex/o"}]}, {"@id": "http://ex/o2"}]}})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n"
                             "<http://ex/s> <http://ex/p> <http://ex/o2> .\n",
                             "http://ex/doc");
    }
    SUBCASE("in an id map with the key @none") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@container": "@id"}}, "@id": "http://ex/s", "p": {"@none": {"@set": [{"http://ex/q": "v"}]}}})",
                             "<http://ex/s> <http://ex/p> _:b0 .\n"
                             "_:b0 <http://ex/q> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("in a type map with the key @none") {
        jsonld_test_positive(R"({"@context": {"p": {"@id": "http://ex/p", "@container": "@type"}}, "@id": "http://ex/s", "p": {"@none": {"@set": [{"@id": "http://ex/o"}]}}})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("a token that starts no json value is broken json in a value that the parser reads") {
    auto const check = [](std::string doc) {
        auto const r = parse_with_remote_documents(std::move(doc), "http://ex/doc", {});
        CAPTURE(r.quads);
        CAPTURE(r.errors);
        CHECK(r.error_type == ParsingError::Type::BadSyntax);
        CHECK(r.errors != "");
    };
    SUBCASE("as a property value") {
        check(R"({"@id": "http://ex/s", "http://ex/p": @, "http://ex/q": "v"})");
    }
    SUBCASE("in an array value") {
        check(R"({"@id": "http://ex/s", "http://ex/p": [@, "v"]})");
    }
    SUBCASE("in a @list") {
        check(R"({"@id": "http://ex/s", "http://ex/p": {"@list": [@]}})");
    }
}

TEST_CASE("broken json in a scalar without an active property is broken json") {
    // the expansion drops such a scalar, so simdjson on-demand does not read it
    auto const check = [](std::string doc) {
        auto const r = parse_with_remote_documents(std::move(doc), "http://ex/doc", {});
        CAPTURE(r.quads);
        CAPTURE(r.errors);
        CHECK(r.error_type == ParsingError::Type::BadSyntax);
        CHECK(r.errors != "");
    };
    SUBCASE("a broken atom in a top-level array") {
        check(R"([tru, {"@id": "http://ex/s", "http://ex/p": "v"}])");
    }
    SUBCASE("a token that starts no json value in a top-level array") {
        check(R"([{"@id": "http://ex/s", "http://ex/p": "v"}, @])");
    }
    SUBCASE("a token that starts no json value in a @graph array") {
        check(R"({"@id": "http://ex/s", "@graph": [@]})");
    }
}

TEST_CASE("a number token that is no json number is broken json") {
    auto const check = [](std::string doc) {
        auto const r = parse_with_remote_documents(std::move(doc), "http://ex/doc", {});
        CAPTURE(r.quads);
        CAPTURE(r.errors);
        CHECK(r.error_type == ParsingError::Type::BadSyntax);
        CHECK(r.errors != "");
    };
    SUBCASE("as a property value") {
        check(R"({"@id": "http://ex/s", "http://ex/p": 1.2.3})");
    }
    SUBCASE("with a leading zero") {
        check(R"({"@id": "http://ex/s", "http://ex/p": 01})");
    }
    SUBCASE("in a term that is dropped") {
        check(R"({"@id": "http://ex/s", "http://ex/p": "v", "x": 1.2.3})");
    }
    SUBCASE("in a json literal") {
        check(R"({"@context": {"j": {"@id": "http://ex/j", "@type": "@json"}}, "@id": "http://ex/s", "j": {"a": 1.2.3}})");
    }
}

TEST_CASE("broken json in @language or @direction next to @type in a term definition is broken json") {
    // with @type, the steps 22 and 23 of the term definition do not read @language and @direction
    auto const check = [](std::string doc) {
        auto const r = parse_with_remote_documents(std::move(doc), "http://ex/doc", {});
        CAPTURE(r.quads);
        CAPTURE(r.errors);
        CHECK(r.error_type == ParsingError::Type::BadSyntax);
        CHECK(r.errors != "");
    };
    SUBCASE("a token that starts no json value in @language") {
        check(R"({"@context": {"t": {"@id": "http://ex/t", "@type": "@id", "@language": @}}, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("a token that starts no json value in @direction") {
        check(R"({"@context": {"t": {"@id": "http://ex/t", "@type": "@id", "@direction": @}}, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("a broken atom in @language") {
        check(R"({"@context": {"t": {"@id": "http://ex/t", "@type": "@id", "@language": tru}}, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
    SUBCASE("a broken escape in @direction") {
        check(R"({"@context": {"t": {"@id": "http://ex/t", "@type": "@id", "@direction": "e\qn"}}, "@id": "http://ex/s", "http://ex/p": "v"})");
    }
}

TEST_CASE("an unused scalar entry of a node object at the depth limit of simdjson") {
    // the node object is at the deepest level of the document that simdjson allows for an object in debug builds.
    // the entry "x" is dropped and is one level deeper, but a scalar has no nesting levels below it.
    static constexpr size_t arrays = simdjson::DEFAULT_MAX_DEPTH - 3;
    std::string const open(arrays, '['), close(arrays, ']');
    auto const r = parse_with_remote_documents(R"({"@id": "http://ex/s", "http://ex/p": )" + open + R"({"@id": "http://ex/o", "x": 1, "http://ex/q": "v"})" + close + "}", "http://ex/doc", {});
    CHECK(r.errors == "");
    CHECK(r.quads == "<http://ex/s> <http://ex/p> <http://ex/o> .\n<http://ex/o> <http://ex/q> \"v\" .\n");
}

TEST_CASE("an unused entry of a node object nested deeper than the depth limit of simdjson") {
    // with the development checks, simdjson asserts when it opens an array at its depth limit, so the parser stops there with a stack limit error.
    // without the development checks, the depth is only limited by stack_space_limit
    static constexpr size_t arrays = simdjson::DEFAULT_MAX_DEPTH + 10;
    std::string const open(arrays, '['), close(arrays, ']');
    auto const r = parse_with_remote_documents(R"({"@id": "http://ex/s", "x": )" + open + close + R"(, "http://ex/p": "v"})", "http://ex/doc", {});
    CAPTURE(r.errors);
    if constexpr (simdjson_asserts_depth_limit) {
        CHECK(r.errors.starts_with("stack limit"));
        CHECK(r.error_type == ParsingError::Type::LimitExceeded);
        CHECK(r.quad_count == 0);
    } else {
        CHECK(r.errors == "");
        CHECK(r.quads == "<http://ex/s> <http://ex/p> \"v\" .\n");
    }
}

TEST_CASE("a term with a keyword-like value in a protected context is not protected") {
    // the value of x has the form of a keyword, so x has no term definition and the next context may define it
    SUBCASE("a string, then a definition") {
        jsonld_test_positive(R"({"@context": [{"@protected": true, "x": "@ignoreMe"}, {"x": "http://ex/x"}], "@id": "http://ex/s", "x": "v"})",
                             "<http://ex/s> <http://ex/x> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("a @reverse, then null") {
        jsonld_test_positive(R"({"@context": [{"@vocab": "http://ex/v#", "@protected": true, "x": {"@reverse": "@ignoreMe"}}, {"x": null}], "@id": "http://ex/s", "x": "v", "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
}

TEST_CASE("a term with a keyword-like @id and other entries") {
    // the term is ignored (14.2.2), so steps 19 to 27 do not check its other entries
    SUBCASE("invalid @container") {
        jsonld_test_positive(R"({"@context": {"t": {"@id": "@ignoreMe", "@container": "@bogus"}}, "@id": "http://ex/s", "http://ex/p": "v"})",
                             "<http://ex/s> <http://ex/p> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("unknown entry") {
        jsonld_test_positive(R"({"@context": {"t": {"@id": "@ignoreMe", "@foo": 1}}, "@id": "http://ex/s", "http://ex/p": "v"})",
                             "<http://ex/s> <http://ex/p> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("protected term before it, map") {
        jsonld_test_positive(R"({"@context": [{"@protected": true, "t": "http://ex/t"}, {"t": {"@id": "@ignoreMe"}}], "@id": "http://ex/s", "http://ex/p": "v"})",
                             "<http://ex/s> <http://ex/p> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("protected term before it, string") {
        jsonld_test_positive(R"({"@context": [{"@protected": true, "t": "http://ex/t"}, {"t": "@ignoreMe"}], "@id": "http://ex/s", "http://ex/p": "v"})",
                             "<http://ex/s> <http://ex/p> \"v\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("another term uses it before its own definition") {
        jsonld_test_positive(R"({"@context": {"@vocab": "http://ex/v#", "A": {"@id": "B"}, "B": {"@id": "@ignoreMe", "@container": "@bogus"}}, "@id": "http://ex/s", "A": {"@id": "http://ex/o"}, "http://ex/z": "z"})",
                             "<http://ex/s> <http://ex/v#B> <http://ex/o> .\n"
                             "<http://ex/s> <http://ex/z> \"z\" .\n",
                             "http://ex/doc");
    }
    SUBCASE("broken json in another entry") {
        jsonld_test_negative(R"({"@context": {"t": {"@id": "@ignoreMe", "x": [tru]}}, "@id": "http://ex/s", "http://ex/p": "v"})",
                             "http://ex/doc");
    }
}

TEST_CASE("a null context after a protected term with a keyword-like value") {
    // the value of x has the form of a keyword, so x has no term definition and does not protect the context
    SUBCASE("string") {
        jsonld_test_positive(R"({"@context": {"@protected": true, "x": "@ignoreMe"}, "@id": "http://ex/s", "http://ex/p": {"@context": null, "@id": "http://ex/o"}})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n",
                             "http://ex/doc");
    }
    SUBCASE("@reverse") {
        jsonld_test_positive(R"({"@context": {"@protected": true, "x": {"@reverse": "@ignoreMe"}}, "@id": "http://ex/s", "http://ex/p": {"@context": null, "@id": "http://ex/o"}})",
                             "<http://ex/s> <http://ex/p> <http://ex/o> .\n",
                             "http://ex/doc");
    }
    SUBCASE("a protected term with a definition still blocks the null context") {
        jsonld_test_negative(R"({"@context": {"@protected": true, "x": "@ignoreMe", "y": "http://ex/y"}, "@id": "http://ex/s", "http://ex/p": {"@context": null, "@id": "http://ex/o"}})",
                             "http://ex/doc");
    }
}
