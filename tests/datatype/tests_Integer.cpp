#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include <doctest/doctest.h>
#include <rdf4cpp.hpp>

using namespace rdf4cpp;
using namespace datatypes;

TEST_CASE("integer capabilities") {
    static_assert(datatypes::LiteralDatatype<datatypes::xsd::Integer>);
    static_assert(datatypes::NumericLiteralDatatype<datatypes::xsd::Integer>);
    static_assert(datatypes::LogicalLiteralDatatype<datatypes::xsd::Integer>);
    static_assert(!datatypes::PromotableLiteralDatatype<datatypes::xsd::Integer>);
    static_assert(datatypes::SubtypedLiteralDatatype<datatypes::xsd::Integer>);
    static_assert(datatypes::xsd::Integer::subtype_rank == 1);
    static_assert(datatypes::ComparableLiteralDatatype<datatypes::xsd::Integer>);
    static_assert(datatypes::FixedIdLiteralDatatype<datatypes::xsd::Integer>);
    static_assert(std::numeric_limits<datatypes::xsd::Integer::cpp_type::small_type>::digits10 > 16);
}

TEST_CASE("Datatype Integer") {
    CHECK(storage::default_node_storage.has_specialized_storage_for(datatypes::xsd::Integer::fixed_id));

    constexpr auto correct_type_iri_cstr = "http://www.w3.org/2001/XMLSchema#integer";

    CHECK(std::string(datatypes::xsd::Integer::identifier) == correct_type_iri_cstr);

    auto type_iri = IRI(datatypes::xsd::Integer::identifier);
    CHECK(type_iri.identifier() == correct_type_iri_cstr);

    Int128 value = 1;
    auto lit1 = Literal::make_typed_from_value<datatypes::xsd::Integer>(value);
    CHECK(lit1.value<datatypes::xsd::Integer>() == value);
    CHECK(lit1.lexical_form() == to_string(value));

    value = -2147483648;
    auto lit2 = Literal::make_typed_from_value<datatypes::xsd::Integer>(value);
    CHECK(lit2.value<datatypes::xsd::Integer>() == value);
    CHECK(lit2.lexical_form() == to_string(value));

    value = 2147483647;
    auto lit3 = Literal::make_typed_from_value<datatypes::xsd::Integer>(value);
    CHECK(lit3.value<datatypes::xsd::Integer>() == value);
    CHECK(lit3.lexical_form() == to_string(value));

    //Testing Literal Constructor
    value = 1;
    auto lit4 = Literal::make_typed(to_string(value), type_iri);
    CHECK(lit4.value<datatypes::xsd::Integer>() == value);

    value = 2147483647;
    auto lit5 = Literal::make_typed(to_string(value), type_iri);
    CHECK(lit5.value<datatypes::xsd::Integer>() == value);

    auto lit6 = Literal::make_typed("+1", type_iri);
    CHECK(lit6.value<datatypes::xsd::Integer>() == 1);

    value = std::numeric_limits<int64_t>::max();
    auto lit7 = Literal::make_typed_from_value<datatypes::xsd::Integer>(value);
    CHECK(lit7.value<datatypes::xsd::Integer>() == value);
    CHECK(lit7.lexical_form() == to_string(value));

    value = std::numeric_limits<int64_t>::min();
    auto lit8 = Literal::make_typed_from_value<datatypes::xsd::Integer>(value);
    CHECK(lit8.value<datatypes::xsd::Integer>() == value);
    CHECK(lit8.lexical_form() == to_string(value));

    CHECK(lit1 != lit2);
    CHECK(lit2 != lit3);
    CHECK(lit1 == lit4);
    CHECK(lit3 == lit5);
    CHECK(lit4 == lit6);
    CHECK(lit4.value<datatypes::xsd::Integer>() == lit6.value<datatypes::xsd::Integer>());

    // suppress warnings regarding attribute ‘nodiscard’
    Literal no_discard_dummy;

    CHECK_THROWS_WITH_AS(no_discard_dummy = Literal::make_typed("a23dg", type_iri), doctest::Contains("http://www.w3.org/2001/XMLSchema#integer parsing error: "), InvalidNode);
    CHECK_THROWS(no_discard_dummy = Literal::make_typed("2.2e-308", type_iri));
    for (auto const s : {"", "-", "+", "+-5", "-+5"}) {
        CHECK_THROWS_AS(no_discard_dummy = Literal::make_typed(s, type_iri), InvalidNode);
    }
}

TEST_CASE("Datatype Integer big parsing") {
    // values that do not fit into Int128 => parsed by boost::multiprecision
    using V = datatypes::xsd::Integer::cpp_type;
    using Big = V::big_type;
    IRI const type_iri{datatypes::xsd::Integer::identifier};
    std::string const digits = "123456789012345678901234567890123456789012345";
    V const big{Big{digits}};
    V const neg_big{Big{"-" + digits}};

    auto value_of = [&](std::string_view s) {
        return Literal::make_typed(s, type_iri).value<datatypes::xsd::Integer>();
    };

    CHECK(value_of(digits) == big);
    CHECK(value_of("+" + digits) == big);
    CHECK(value_of("-" + digits) == neg_big);
    // leading zeros must not be interpreted as octal prefix
    CHECK(value_of("000" + digits) == big);
    CHECK(value_of("+000" + digits) == big);
    CHECK(value_of("-000" + digits) == neg_big);
    CHECK(value_of("-0" + digits + "9") == V{Big{"-" + digits + "9"}});

    Literal no_discard_dummy;
    for (auto const &prefix : {"+-", "-+", "--", "++", "0x", "-0x", "+0x", "0X", " ", "-0-", "0+", "00-"}) {
        INFO(std::string{prefix});
        CHECK_THROWS_AS(no_discard_dummy = Literal::make_typed(prefix + digits, type_iri), InvalidNode);
    }
    for (auto const &suffix : {"a", "-", "+", " ", ".0", "e5"}) {
        INFO(std::string{suffix});
        CHECK_THROWS_AS(no_discard_dummy = Literal::make_typed(digits + suffix, type_iri), InvalidNode);
    }
}

TEST_CASE("Datatype Integer zero parsing") {
    IRI const type_iri{datatypes::xsd::Integer::identifier};
    for (auto const s : {"0", "-0", "+0", "000", "-000", "+000"}) {
        CHECK(Literal::make_typed(s, type_iri).value<datatypes::xsd::Integer>() == 0);
    }
    CHECK(Literal::make_typed("-012", type_iri).value<datatypes::xsd::Integer>() == -12);
    CHECK(Literal::make_typed("-09", type_iri).value<datatypes::xsd::Integer>() == -9);
}

TEST_CASE("Datatype Integer overread UB") {
    std::string const s = "123456";
    std::string_view const sv{ s.data(), 3 };

    auto const lit = Literal::make_typed(sv, IRI{datatypes::xsd::Integer::identifier});
    CHECK(lit.value<datatypes::xsd::Integer>() == 123);
}

TEST_CASE("other int types serializing") {
    using namespace datatypes::xsd;

    auto lit1 = Literal::make_typed_from_value<Int>(std::numeric_limits<Int::cpp_type>::min());
    CHECK(lit1.lexical_form() == std::to_string(std::numeric_limits<Int::cpp_type>::min()));
}

TEST_CASE("integer inlining") {
    SUBCASE("small") {
        auto lit = Literal::make_typed_from_value<xsd::Integer>((1l << 41) - 1);
        CHECK(lit.backend_handle().is_inlined());
    }

    SUBCASE("too large") {
        auto lit = Literal::make_typed<xsd::Integer>("9999999999999999999999");
        CHECK(!lit.backend_handle().is_inlined());
    }
}

TEST_CASE("integer min unm") {
    CHECK(!(-Literal::make_typed_from_value<xsd::Integer>(std::numeric_limits<xsd::Integer::cpp_type::small_type>::min())).null());
}
