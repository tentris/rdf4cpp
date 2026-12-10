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

TEST_CASE("integer numeric_limits") {
    using T = datatypes::xsd::Integer::cpp_type;
    using L = std::numeric_limits<T>;
    using BL = std::numeric_limits<T::big_type>;
    static_assert(L::is_specialized);
    static_assert(L::is_exact == BL::is_exact);
    static_assert(L::is_integer == BL::is_integer);
    static_assert(L::is_signed == BL::is_signed);
    static_assert(L::is_bounded == BL::is_bounded);
    static_assert(L::digits == BL::digits);
    static_assert(L::radix == BL::radix);
    static_assert(std::same_as<decltype(L::max()), T>);
    CHECK(L::max() == T{BL::max()});
    CHECK(L::min() == T{BL::min()});
    CHECK(L::lowest() == T{BL::lowest()});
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

TEST_CASE("Datatype Integer invalid character parsing") {
    IRI const type_iri{datatypes::xsd::Integer::identifier};
    Literal no_discard_dummy;

    // the characters after a NUL are part of the lexical form
    CHECK_THROWS_AS(no_discard_dummy = Literal::make_typed(std::string_view{"1\0", 2}, type_iri), InvalidNode);
    CHECK_THROWS_AS(no_discard_dummy = Literal::make_typed(std::string_view{"5\0garbage", 9}, type_iri), InvalidNode);
    // the parse of a text with few digits gives the error of the parser for the small type
    CHECK_THROWS_WITH_AS(no_discard_dummy = Literal::make_typed("12a", type_iri), "http://www.w3.org/2001/XMLSchema#integer parsing error: found a, invalid for datatype", InvalidNode);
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

TEST_CASE("PrecisionVariant") {
    using I = xsd::Integer;
    using Small = I::cpp_type::small_type;
    using Big = I::cpp_type::big_type;

    namespace dtl = dice::template_library;

    std::string const small_max = "170141183460469231731687303715884105727";
    std::string const small_min = "-170141183460469231731687303715884105728";
    std::string const small_max_p1 = "170141183460469231731687303715884105728";
    std::string const small_min_m1 = "-170141183460469231731687303715884105729";
    std::string const huge = "123456789012345678901234567890123456789012345";

    static constexpr auto is_small = [](Literal const &l) { return dtl::holds_alternative<Small>(l.value<I>()); };
    static constexpr auto is_big = [](Literal const &l) { return dtl::holds_alternative<Big>(l.value<I>()); };

    REQUIRE(to_string(std::numeric_limits<Small>::max()) == small_max);
    REQUIRE(to_string(std::numeric_limits<Small>::min()) == small_min);

    SUBCASE("from string") {
        for (auto const &s : {std::string{"0"}, std::string{"42"}, std::string{"-42"}, small_max, small_min}) {
            INFO(s);
            auto const lit = Literal::make_typed<I>(s);
            CHECK(is_small(lit));
            CHECK(lit.value<I>() == I::cpp_type{Big{s}});
        }
        for (auto const &s : {small_max_p1, small_min_m1, huge, "-" + huge}) {
            INFO(s);
            auto const lit = Literal::make_typed<I>(s);
            CHECK(is_big(lit));
            CHECK(lit.value<I>() == I::cpp_type{Big{s}});
        }

        // more digits than Small can hold, but value fits into Small
        auto const lz = Literal::make_typed<I>("+0000000000000000000000000000000000000000000042");
        CHECK(is_small(lz));
        CHECK(lz.value<I>() == 42);

        auto const lz_neg = Literal::make_typed<I>("-0000000000000000000000000000000000000000000042");
        CHECK(is_small(lz_neg));
        CHECK(lz_neg.value<I>() == -42);
    }

    SUBCASE("to string") {
        CHECK(Literal::make_typed_from_value<I>(Small{0}).lexical_form() == "0");
        CHECK(Literal::make_typed_from_value<I>(Small{-42}).lexical_form() == "-42");
        CHECK(Literal::make_typed_from_value<I>(std::numeric_limits<Small>::max()).lexical_form() == small_max);
        CHECK(Literal::make_typed_from_value<I>(std::numeric_limits<Small>::min()).lexical_form() == small_min);

        CHECK(Literal::make_typed_from_value<I>(Big{small_max_p1}).lexical_form() == small_max_p1);
        CHECK(Literal::make_typed_from_value<I>(Big{small_min_m1}).lexical_form() == small_min_m1);
        CHECK(Literal::make_typed_from_value<I>(Big{huge}).lexical_form() == huge);
        CHECK(Literal::make_typed_from_value<I>(Big{"-" + huge}).lexical_form() == "-" + huge);

        // big type holding a value that would fit into small
        CHECK(is_small(Literal::make_typed_from_value<I>(Big{42})));
        CHECK(is_small(Literal::make_typed_from_value<I>(Big{-42})));
        CHECK(is_small(Literal::make_typed_from_value<I>(Big{0})));
        CHECK(is_small(Literal::make_typed_from_value<I>(Big{small_max})));
        CHECK(is_small(Literal::make_typed_from_value<I>(Big{small_min})));
        CHECK(dtl::holds_alternative<Small>(I::cpp_type{Big{42}}));
        CHECK(dtl::holds_alternative<Small>(I::cpp_type{Big{small_max}}));
        CHECK(dtl::holds_alternative<Small>(I::cpp_type{Big{small_min}}));
        CHECK(dtl::holds_alternative<Big>(I::cpp_type{Big{small_max_p1}}));
        CHECK(dtl::holds_alternative<Big>(I::cpp_type{Big{small_min_m1}}));
        CHECK(Literal::make_typed_from_value<I>(Big{42}).lexical_form() == "42");
        CHECK(Literal::make_typed_from_value<I>(Big{-42}).lexical_form() == "-42");
        CHECK(Literal::make_typed_from_value<I>(Big{0}).lexical_form() == "0");

        // canonical form of parsed values
        CHECK(is_small(Literal::make_typed<I>("+00042")));
        CHECK(Literal::make_typed<I>("+00042").lexical_form() == "42");
        CHECK(Literal::make_typed<I>("-000" + huge).lexical_form() == "-" + huge);
        CHECK(Literal::make_typed<I>("+000" + small_max_p1).lexical_form() == small_max_p1);

        // round trip
        for (auto const &s : {small_max, small_min, small_max_p1, small_min_m1, huge, "-" + huge}) {
            INFO(s);
            CHECK(Literal::make_typed<I>(s).lexical_form() == s);
        }
    }

    SUBCASE("operators") {
        auto const max = Literal::make_typed_from_value<I>(std::numeric_limits<Small>::max());
        auto const min = Literal::make_typed_from_value<I>(std::numeric_limits<Small>::min());
        auto const one = Literal::make_typed_from_value<I>(Small{1});
        auto const two = Literal::make_typed_from_value<I>(Small{2});
        auto const big = Literal::make_typed<I>(huge);
        auto const max_p1 = Literal::make_typed<I>(small_max_p1);

        CHECK(is_small(max));
        CHECK(is_small(min));
        CHECK(is_small(one));
        CHECK(is_small(two));
        CHECK(is_big(big));
        CHECK(is_big(max_p1));

        SUBCASE("small op small stays small") {
            auto const r = two + one;
            CHECK(r.datatype_eq<I>());
            CHECK(is_small(r));
            CHECK(r.value<I>() == 3);
            CHECK(is_small(one - two));
            CHECK((one - two).value<I>() == -1);
            CHECK(is_small(two * two));
            CHECK((two * two).value<I>() == 4);
            CHECK(is_small(-two));
            CHECK((-two).value<I>() == -2);
        }

        SUBCASE("small op small promotes to big") {
            auto const add = max + one;
            CHECK(add.datatype_eq<I>());
            CHECK(is_big(add));
            CHECK(add.lexical_form() == small_max_p1);
            CHECK(add == max_p1);

            auto const sub = min - one;
            CHECK(sub.datatype_eq<I>());
            CHECK(is_big(sub));
            CHECK(sub.lexical_form() == small_min_m1);

            auto const mul = max * two;
            CHECK(mul.datatype_eq<I>());
            CHECK(is_big(mul));
            CHECK(mul.value<I>() == I::cpp_type{Big{small_max} * 2});

            auto const sq = max * max;
            CHECK(is_big(sq));
            CHECK(sq.value<I>() == I::cpp_type{Big{small_max} * Big{small_max}});

            auto const neg = -min;
            CHECK(neg.datatype_eq<I>());
            CHECK(is_big(neg));
            CHECK(neg.lexical_form() == small_max_p1);

            auto const abs = min.abs();
            CHECK(is_big(abs));
            CHECK(abs.lexical_form() == small_max_p1);
        }

        SUBCASE("mixed small and big") {
            CHECK((big + one).value<I>() == I::cpp_type{Big{huge} + 1});
            CHECK((one + big).value<I>() == I::cpp_type{Big{huge} + 1});
            CHECK((big - one).value<I>() == I::cpp_type{Big{huge} - 1});
            CHECK((one - big).value<I>() == I::cpp_type{1 - Big{huge}});
            CHECK((big * two).value<I>() == I::cpp_type{Big{huge} * 2});
            CHECK((-big).lexical_form() == "-" + huge);
            CHECK((big * big).value<I>() == I::cpp_type{Big{huge} * Big{huge}});
        }

        SUBCASE("big result fitting into small") {
            auto const r = max_p1 - one;
            CHECK(r.datatype_eq<I>());
            CHECK(is_small(r));
            CHECK(r.value<I>() == std::numeric_limits<Small>::max());
            CHECK(r.lexical_form() == small_max);
            CHECK(r == max);
            CHECK(is_small(big - big));
            CHECK((big - big).value<I>() == 0);
            CHECK(is_small(max_p1 + (-one)));
            CHECK(is_small(-max_p1));
            CHECK((-max_p1).value<I>() == std::numeric_limits<Small>::min());
            CHECK(is_small(big + (-big)));
            CHECK(is_small((big * two) - big - big));
            CHECK((big - big).ebv() == TriBool::False);
        }

        SUBCASE("division") {
            auto const r = max_p1 / two;
            CHECK(r.datatype_eq<xsd::Decimal>());
            CHECK(dtl::holds_alternative<xsd::Decimal::cpp_type::small_type>(r.value<xsd::Decimal>()));
            CHECK(r.lexical_form() == "85070591730234615865843651857942052864.0");
        }

        SUBCASE("comparison") {
            CHECK(max.compare(max_p1) == std::partial_ordering::less);
            CHECK(max_p1.compare(max) == std::partial_ordering::greater);
            CHECK(min.compare(Literal::make_typed<I>(small_min_m1)) == std::partial_ordering::greater);
            CHECK(big.compare(one) == std::partial_ordering::greater);
            CHECK(max_p1.compare(max + one) == std::partial_ordering::equivalent);
            CHECK(is_small(max_p1 - one));
            CHECK(Literal::make_typed_from_value<I>(Big{42}).compare(Literal::make_typed_from_value<I>(Small{42})) == std::partial_ordering::equivalent);
        }
    }
}
