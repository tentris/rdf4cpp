#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include <doctest/doctest.h>
#include <rdf4cpp.hpp>

#include <chrono>

using namespace rdf4cpp;

TEST_CASE("decimal capabilities") {
    static_assert(datatypes::LiteralDatatype<datatypes::xsd::Decimal>);
    static_assert(datatypes::NumericLiteralDatatype<datatypes::xsd::Decimal>);
    static_assert(datatypes::LogicalLiteralDatatype<datatypes::xsd::Decimal>);
    static_assert(datatypes::PromotableLiteralDatatype<datatypes::xsd::Decimal>);
    static_assert(datatypes::xsd::Decimal::promotion_rank == 2);
    static_assert(!datatypes::SubtypedLiteralDatatype<datatypes::xsd::Decimal>);
    static_assert(datatypes::ComparableLiteralDatatype<datatypes::xsd::Decimal>);
    static_assert(datatypes::FixedIdLiteralDatatype<datatypes::xsd::Decimal>);
    static_assert(datatypes::InlineableLiteralDatatype<datatypes::xsd::Decimal>);
}

TEST_CASE("decimal numeric_limits") {
    using T = datatypes::xsd::Decimal::cpp_type;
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
    CHECK(L::epsilon() == T{BL::epsilon()});
}

TEST_CASE("Datatype Decimal") {
    CHECK(storage::default_node_storage.has_specialized_storage_for(datatypes::xsd::Decimal::fixed_id));

    constexpr auto correct_type_iri_cstr = "http://www.w3.org/2001/XMLSchema#decimal";

    CHECK(std::string(datatypes::xsd::Decimal::identifier) == correct_type_iri_cstr);

    auto type_iri = IRI(datatypes::xsd::Decimal::identifier);
    CHECK(type_iri.identifier() == correct_type_iri_cstr);

    using type = datatypes::xsd::Decimal::cpp_type;

    std::string rdf_dbl_1_0{"1.0"};
    std::string rdf_dbl_0_0{"0.0"};

    type value = type(type::small_type{1.00});
    auto lit1 = Literal::make_typed_from_value<datatypes::xsd::Decimal>(value);
    CHECK(lit1.value<datatypes::xsd::Decimal>() == value);
    CHECK(lit1.lexical_form() == rdf_dbl_1_0);

    value = type(type::small_type{64582165456988.6235896});
    auto lit2 = Literal::make_typed_from_value<datatypes::xsd::Decimal>(value);
    CHECK(lit2.value<datatypes::xsd::Decimal>() == value);

    value = type(type::small_type{-64524654389.12345678});
    auto lit3 = Literal::make_typed_from_value<datatypes::xsd::Decimal>(value);
    CHECK(lit3.value<datatypes::xsd::Decimal>() == value);

    value = type(type::small_type{1.0});
    auto lit4 = Literal::make_typed(to_string(dice::template_library::get<0>(value)), type_iri);
    CHECK(lit4.value<datatypes::xsd::Decimal>() == value);
    CHECK(lit4.lexical_form() == rdf_dbl_1_0);

    value = type{type::small_type{"64582165456988.235046"}};
    auto lit5 = Literal::make_typed("64582165456988.235046", type_iri);
    CHECK(lit5.value<datatypes::xsd::Decimal>() == value);

    value = type{type::small_type{1}};
    auto lit6 = Literal::make_typed("1.", type_iri);
    CHECK(lit6.value<datatypes::xsd::Decimal>() == value);
    CHECK(lit6.lexical_form() == rdf_dbl_1_0);

    auto lit7 = Literal::make_typed(rdf_dbl_1_0, type_iri);
    CHECK(lit7.value<datatypes::xsd::Decimal>() == value);
    CHECK(lit7.lexical_form() == rdf_dbl_1_0);

    auto lit8 = Literal::make_typed("1.00", type_iri);
    CHECK(lit8.value<datatypes::xsd::Decimal>() == value);
    CHECK(lit8.lexical_form() == rdf_dbl_1_0);

    value = type{type::small_type{"3.111"}};
    auto lit10 = Literal::make_typed_from_value<datatypes::xsd::Decimal>(value);
    CHECK(lit10.value<datatypes::xsd::Decimal>() == value);

    value = type{type::small_type{0}};
    auto lit11 = Literal::make_typed_from_value<datatypes::xsd::Decimal>(value);
    CHECK(lit11.value<datatypes::xsd::Decimal>() == value);
    CHECK(lit11.lexical_form() == rdf_dbl_0_0);

    value = type{type::small_type{1.0}};
    auto lit12 = Literal::make_typed("+1.0000", type_iri);
    CHECK(lit12.value<datatypes::xsd::Decimal>() == value);
    CHECK(lit12.lexical_form() == rdf_dbl_1_0);

    value = type{type::small_type{"0.000000005"}};
    auto lit13 = Literal::make_typed_from_value<datatypes::xsd::Decimal>(value);
    CHECK(lit13.value<datatypes::xsd::Decimal>() == value);
    CHECK(lit13.lexical_form() == "0.000000005");

    value = type{type::small_type{6000000000.0}};
    auto lit14 = Literal::make_typed_from_value<datatypes::xsd::Decimal>(value);
    CHECK(lit14.value<datatypes::xsd::Decimal>() == value);
    CHECK(lit14.lexical_form() == "6000000000.0");

    CHECK(lit1 != lit2);
    CHECK(lit2 != lit3);
    CHECK(lit1 == lit4);
    CHECK(lit6 == lit7);
    CHECK(lit6 == lit8);
    CHECK(lit7 == lit8);
    CHECK(lit1 == lit12);
    CHECK(lit4 == lit12);
    CHECK(lit6 == lit12);
    CHECK(lit7 == lit12);
    CHECK(lit8 == lit12);
    CHECK(lit6.value<datatypes::xsd::Decimal>() == lit7.value<datatypes::xsd::Decimal>());
    CHECK(lit6.value<datatypes::xsd::Decimal>() == lit8.value<datatypes::xsd::Decimal>());
    CHECK(lit7.value<datatypes::xsd::Decimal>() == lit7.value<datatypes::xsd::Decimal>());

    // suppress warnings regarding attribute ‘nodiscard’
    Literal no_discard_dummy;

    CHECK_THROWS_WITH_AS(no_discard_dummy = Literal::make_typed("NAN", type_iri), "http://www.w3.org/2001/XMLSchema#decimal parsing error: non-numeric char found", InvalidNode);

    CHECK_THROWS_WITH_AS(no_discard_dummy = Literal::make_typed("INF", type_iri), "http://www.w3.org/2001/XMLSchema#decimal parsing error: non-numeric char found", InvalidNode);

    CHECK_THROWS_WITH_AS(no_discard_dummy = Literal::make_typed("454sdsd", type_iri), "http://www.w3.org/2001/XMLSchema#decimal parsing error: non-numeric char found", InvalidNode);

    CHECK_THROWS_WITH_AS(no_discard_dummy = Literal::make_typed("2.225E-307", type_iri), "http://www.w3.org/2001/XMLSchema#decimal parsing error: non-numeric char found", InvalidNode);

    CHECK_THROWS_WITH_AS(no_discard_dummy = Literal::make_typed("+-5", type_iri), "http://www.w3.org/2001/XMLSchema#decimal parsing error: non-numeric char found", InvalidNode);

    for (auto const s : {"", "-", "+", ".", "-."}) {
        CHECK_THROWS_WITH_AS(no_discard_dummy = Literal::make_typed(s, type_iri), "http://www.w3.org/2001/XMLSchema#decimal parsing error: no digits found", InvalidNode);
    }
}

TEST_CASE("precision") {
    // xsd:decimal requires totalDigits to be >= 18
    // see: https://www.w3.org/TR/2004/REC-xmlschema-2-20041028/#dt-decimal

    using datatypes::xsd::Decimal;
    using cpp_type = Decimal::cpp_type;

    static_assert(std::numeric_limits<cpp_type::small_type>::digits10 >= 18);

    cpp_type::small_type const i = pow(cpp_type::small_type{10}, 18) - cpp_type::small_type{1};
    cpp_type::small_type const x = i * (cpp_type::small_type{1} / pow(cpp_type::small_type{10}, 18));

    Literal const lit = Literal::make_typed_from_value<datatypes::xsd::Decimal>(x);
    CHECK(lit.lexical_form() == "0.999999999999999999");
}

TEST_CASE("Datatype Decimal buffer overread UB") {
    std::string const s = "123.456";
    std::string_view const sv{s.data(), 5};

    auto const lit = Literal::make_typed(sv, IRI{datatypes::xsd::Decimal::identifier});
    CHECK(lit.value<datatypes::xsd::Decimal>() == datatypes::xsd::Decimal::cpp_type{datatypes::xsd::Decimal::cpp_type::small_type{"123.4"}});
}

TEST_CASE("decimal inlining sanity check") {
    using namespace datatypes::xsd;

    SUBCASE("sanity check") {
        auto const l = Literal::make_typed<Decimal>("4.2");
        CHECK(l.is_inlined());
        CHECK(static_cast<double>(dice::template_library::get<0>(l.value<Decimal>())) == 4.2);

        auto const l2 = Literal::make_typed<Decimal>("-1.0");
        CHECK_EQ(l2.value<Decimal>(), -1);

        auto const l3 = Literal::make_typed<Decimal>("1.984612364642233");
        CHECK(!l3.is_inlined());
        CHECK_EQ(l3.value<Decimal>(), Decimal::cpp_type{Decimal::cpp_type::small_type{"1.984612364642233"}});

        auto const l4 = Literal::make_typed<Decimal>("-1.984612364642233");
        CHECK(!l4.is_inlined());
        CHECK_EQ(l4.value<Decimal>(), Decimal::cpp_type{Decimal::cpp_type::small_type{"-1.984612364642233"}});

        auto const l5 = Literal::make_typed<Decimal>("1.8743");
        CHECK(l5.is_inlined());
        CHECK_EQ(l5.value<Decimal>(), Decimal::cpp_type{Decimal::cpp_type::small_type{"1.8743"}});

        auto const l6 = Literal::make_typed<Decimal>("-1.9846");
        CHECK(l6.is_inlined());
        CHECK_EQ(l6.value<Decimal>(), Decimal::cpp_type{Decimal::cpp_type::small_type{"-1.9846"}});
    }

    SUBCASE("normalization") {
        auto l = Literal::make_typed_from_value<Decimal>(Decimal::cpp_type::small_type{40, 1});
        auto l2 = Literal::make_typed_from_value<Decimal>(Decimal::cpp_type::small_type{4, 0});

        CHECK(l.is_inlined());
        CHECK(l2.is_inlined());
        CHECK_EQ(l, l2);
        CHECK_EQ(l.backend_handle(), l2.backend_handle());
    }

    SUBCASE("limits") {
        SUBCASE("unscaled value") {
            // mirrors InlinedDecimal in Decimal.cpp: a 10 bit exponent, the rest of the LiteralID is the signed unscaled value
            static constexpr int64_t unscaled_limit = int64_t{1} << (storage::identifier::LiteralID::width - 10 - 1);

            auto const very_big_value = std::numeric_limits<rdf4cpp::Int128>::max();
            CHECK_GT(very_big_value, std::numeric_limits<int64_t>::max());

            // way over the limit
            auto const l = Literal::make_typed_from_value<Decimal>(Decimal::cpp_type::small_type{very_big_value, 1U});
            CHECK(!l.is_inlined());
            CHECK(l.value<Decimal>() == Decimal::cpp_type{Decimal::cpp_type::small_type{very_big_value, 1U}});

            auto const l2 = Literal::make_typed_from_value<Decimal>(Decimal::cpp_type::small_type{-very_big_value, 1U});
            CHECK(!l2.is_inlined());
            CHECK(l2.value<Decimal>() == Decimal::cpp_type{Decimal::cpp_type::small_type{-very_big_value, 1U}});

            // right above the inlining limit
            auto const l3 = Literal::make_typed_from_value<Decimal>(Decimal::cpp_type::small_type(unscaled_limit, 0));
            CHECK(!l3.is_inlined());
            CHECK(l3.value<Decimal>() == Decimal::cpp_type(Decimal::cpp_type::small_type{unscaled_limit, 0}));

            auto const l4 = Literal::make_typed_from_value<Decimal>(Decimal::cpp_type::small_type(-unscaled_limit - 1, 0));
            CHECK(!l4.is_inlined());
            CHECK(l4.value<Decimal>() == Decimal::cpp_type(Decimal::cpp_type::small_type{-unscaled_limit - 1, 0}));

            // right below the inlining limit
            auto const l5 = Literal::make_typed_from_value<Decimal>(Decimal::cpp_type::small_type(unscaled_limit - 1, 0));
            CHECK(l5.is_inlined());
            CHECK(l5.value<Decimal>() == Decimal::cpp_type(Decimal::cpp_type::small_type{unscaled_limit - 1, 0}));

            auto const l6 = Literal::make_typed_from_value<Decimal>(Decimal::cpp_type::small_type(-unscaled_limit, 0));
            CHECK(l6.is_inlined());
            CHECK(l6.value<Decimal>() == Decimal::cpp_type(Decimal::cpp_type::small_type{-unscaled_limit, 0}));
        }

        SUBCASE("exponent") {
            auto const l = Literal::make_typed_from_value<Decimal>(Decimal::cpp_type::small_type{rdf4cpp::Int128{5}, 1U << 10});
            CHECK(!l.is_inlined());
            CHECK(l.value<Decimal>() == Decimal::cpp_type(Decimal::cpp_type::small_type{5, 1U << 10}));
        }
    }
}

TEST_CASE("decimal limits") {
    using namespace datatypes::xsd;
    SUBCASE("div") {
        CHECK((Literal::make_typed<Decimal>("7000000000000000000") / Literal::make_typed<Decimal>("3")) == Literal::make_typed<Decimal>("2333333333333333333.33333333333333333333"));
        CHECK((Literal::make_typed<Decimal>("10000000000000000000") / Literal::make_typed<Decimal>("3")) == Literal::make_typed<Decimal>("3333333333333333333.33333333333333333333"));
        CHECK((Literal::make_typed<Decimal>("1000000000000000000") / Literal::make_typed<Decimal>("3")) == Literal::make_typed<Decimal>("333333333333333333.33333333333333333333"));
        CHECK(!(Literal::make_typed_from_value<Decimal>(std::numeric_limits<Decimal::cpp_type>::min()) / Literal::make_typed<Decimal>("-1")).null());
        CHECK((Literal::make_typed<Integer>("10000000000000000000") / Literal::make_typed<Integer>("3")) == Literal::make_typed<Decimal>("3333333333333333333.33333333333333333333"));
        CHECK(!(Literal::make_typed_from_value<Integer>(std::numeric_limits<Integer::cpp_type>::min()) / Literal::make_typed<Integer>("-1")).null());
    }
    SUBCASE("cast") {
        CHECK(!Literal::make_typed_from_value<Double>(1.8e38).cast<Decimal>().null());
        CHECK(!Literal::make_typed_from_value<Float>(1.8e38f).cast<Decimal>().null());
        CHECK(Literal::make_typed_from_value<Double>(std::numeric_limits<double>::quiet_NaN()).cast<Decimal>().null());
        CHECK(Literal::make_typed_from_value<Double>(std::numeric_limits<double>::infinity()).cast<Decimal>().null());
        CHECK(Literal::make_typed_from_value<Float>(-std::numeric_limits<float>::infinity()).cast<Decimal>().null());
    }
    SUBCASE("unm") {
        CHECK(!(-Literal::make_typed_from_value<Decimal>(std::numeric_limits<Decimal::cpp_type>::min())).null());
    }
    SUBCASE("compare") {
        CHECK(Literal::make_typed<Decimal>("-0.00000000000000000000000000000000000001") > Literal::make_typed<Decimal>("-17014118346046923173168730371588410572"));
        CHECK(!(Literal::make_typed<Decimal>("-0.00000000000000000000000000000000000001") < Literal::make_typed<Decimal>("-17014118346046923173168730371588410572")));
    }
    SUBCASE("round") {
        CHECK(Literal::make_typed_from_value<Double>(1e-41).cast<Decimal>().ceil() == Literal::make_typed<Decimal>("1"));
        CHECK(Literal::make_typed_from_value<Double>(-1e-41).cast<Decimal>().floor() == Literal::make_typed<Decimal>("-1"));
        // ties towards +inf, https://www.w3.org/TR/xpath-functions-31/#func-round
        CHECK(Literal::make_typed<Decimal>("2.5").round() == Literal::make_typed<Decimal>("3"));
        CHECK(Literal::make_typed<Decimal>("-2.5").round() == Literal::make_typed<Decimal>("-2"));
        CHECK(Literal::make_typed<Decimal>("-2.51").round() == Literal::make_typed<Decimal>("-3"));
    }
    SUBCASE("parse") {
        CHECK(Literal::make_typed<Decimal>("170141183460469231731687303715884105727.0") == Literal::make_typed_from_value<Decimal>(std::numeric_limits<Decimal128>::max()));
        Literal l{};
        CHECK_NOTHROW(l = Literal::make_typed<Decimal>("170141183460469231731687303715884105727.01"));
        CHECK(l.lexical_form() == "170141183460469231731687303715884105727.01");
    }
}

TEST_CASE("decimal possible bug") {
    // This bug only occurs in boost versions < 1.86.0
    auto const lit1 = Literal::make_typed_from_value<datatypes::xsd::Double>(5).cast<rdf4cpp::datatypes::xsd::Decimal>();
    auto const lit2 = Literal::make_typed_from_value<datatypes::xsd::Double>(std::numeric_limits<double>::min()).cast<rdf4cpp::datatypes::xsd::Decimal>();

    auto const div_res = lit1 / lit2; // program crashes here if the bug is present
    CHECK(!div_res.null());
}

TEST_CASE("decimal to float underflow") {
    auto x = Literal::make_typed_from_value<datatypes::xsd::Decimal>(Decimal128{1, 60});
    auto y = x.cast<datatypes::xsd::Float>();

    // underflows float, xsd floatingPointRound yields positive zero
    CHECK_EQ(y, Literal::make_typed_from_value<datatypes::xsd::Float>(0.0f));
    CHECK_FALSE(std::signbit(y.value<datatypes::xsd::Float>()));
    CHECK_EQ(y.lexical_form(), "0.0E0");
}

TEST_CASE("PrecisionVariant") {
    using D = datatypes::xsd::Decimal;
    using Small = D::cpp_type::small_type;
    using Big = D::cpp_type::big_type;
    namespace dtl = dice::template_library;

    std::string const small_max = "170141183460469231731687303715884105727.0";
    std::string const small_min = "-170141183460469231731687303715884105728.0";
    std::string const small_max_p1 = "170141183460469231731687303715884105728.0";
    std::string const small_min_m1 = "-170141183460469231731687303715884105729.0";
    std::string const huge = "123456789012345678901234567890123456789012345.6789";
    std::string const long_frac = "0.123456789012345678901234567890123456789012345";  // too many digits for Small
    std::string const tiny = "0.00000000000000000000000000000000000000000000000001";    // few digits but large exponent, fits Small

    static constexpr auto is_small = [](Literal const &l) { return dtl::holds_alternative<Small>(l.value<D>()); };
    static constexpr auto is_big = [](Literal const &l) { return dtl::holds_alternative<Big>(l.value<D>()); };

    REQUIRE(std::string{std::numeric_limits<Small>::max()} == small_max);
    REQUIRE(std::string{std::numeric_limits<Small>::min()} == small_min);

    SUBCASE("from string") {
        for (auto const &s : {std::string{"0.0"}, std::string{"4.2"}, std::string{"-4.2"}, small_max, small_min, tiny, "-" + tiny,
                              std::string{"17014118346046923173168730371588410572.7"}, std::string{"0.17014118346046923173168730371588410572"}}) {
            INFO(s);
            auto const lit = Literal::make_typed<D>(s);
            CHECK(is_small(lit));
            CHECK(lit.value<D>() == D::cpp_type{Big{s}});
        }
        for (auto const &s : {small_max_p1, small_min_m1, huge, "-" + huge, long_frac, "-" + long_frac,
                              std::string{"170141183460469231731687303715884105727.01"}}) {
            INFO(s);
            auto const lit = Literal::make_typed<D>(s);
            CHECK(is_big(lit));
            CHECK(lit.value<D>() == D::cpp_type{Big{s}});
        }

        // more digits than Small can hold, but value fits into Small
        auto const lz = Literal::make_typed<D>("+0000000000000000000000000000000000000000000004.2");
        CHECK(is_small(lz));
        CHECK(lz.value<D>() == D::cpp_type{Small{"4.2"}});

        auto const tz = Literal::make_typed<D>("-4.2000000000000000000000000000000000000000000000");
        CHECK(is_small(tz));
        CHECK(tz.value<D>() == D::cpp_type{Small{"-4.2"}});
    }

    SUBCASE("to string") {
        CHECK(Literal::make_typed_from_value<D>(Small{0}).lexical_form() == "0.0");
        CHECK(Literal::make_typed_from_value<D>(Small{"-4.2"}).lexical_form() == "-4.2");
        CHECK(Literal::make_typed_from_value<D>(std::numeric_limits<Small>::max()).lexical_form() == small_max);
        CHECK(Literal::make_typed_from_value<D>(std::numeric_limits<Small>::min()).lexical_form() == small_min);

        CHECK(Literal::make_typed_from_value<D>(Big{small_max_p1}).lexical_form() == small_max_p1);
        CHECK(Literal::make_typed_from_value<D>(Big{small_min_m1}).lexical_form() == small_min_m1);
        CHECK(Literal::make_typed_from_value<D>(Big{huge}).lexical_form() == huge);
        CHECK(Literal::make_typed_from_value<D>(Big{"-" + huge}).lexical_form() == "-" + huge);
        CHECK(Literal::make_typed_from_value<D>(Big{long_frac}).lexical_form() == long_frac);

        // big type holding a value that would fit into small
        CHECK(is_small(Literal::make_typed_from_value<D>(Big{42})));
        CHECK(is_small(Literal::make_typed_from_value<D>(Big{"-4.2"})));
        CHECK(is_small(Literal::make_typed_from_value<D>(Big{"-0.005"})));
        CHECK(is_small(Literal::make_typed_from_value<D>(Big{0})));
        CHECK(is_small(Literal::make_typed_from_value<D>(Big{small_max})));
        CHECK(is_small(Literal::make_typed_from_value<D>(Big{small_min})));
        CHECK(is_small(Literal::make_typed_from_value<D>(Big{tiny})));
        CHECK(is_small(Literal::make_typed_from_value<D>(Big{"4.2000000000000000000000000000000000000000000000"})));
        CHECK(dtl::holds_alternative<Small>(D::cpp_type{Big{"4.2"}}));
        CHECK(dtl::holds_alternative<Small>(D::cpp_type{Big{small_max}}));
        CHECK(dtl::holds_alternative<Small>(D::cpp_type{Big{small_min}}));
        CHECK(dtl::holds_alternative<Small>(D::cpp_type{Big{tiny}}));
        CHECK(dtl::holds_alternative<Big>(D::cpp_type{Big{small_max_p1}}));
        CHECK(dtl::holds_alternative<Big>(D::cpp_type{Big{small_min_m1}}));
        CHECK(dtl::holds_alternative<Big>(D::cpp_type{Big{long_frac}}));
        CHECK(Literal::make_typed_from_value<D>(Big{42}).lexical_form() == "42.0");
        CHECK(Literal::make_typed_from_value<D>(Big{"-4.2"}).lexical_form() == "-4.2");
        CHECK(Literal::make_typed_from_value<D>(Big{"-0.005"}).lexical_form() == "-0.005");
        CHECK(Literal::make_typed_from_value<D>(Big{0}).lexical_form() == "0.0");

        // canonical form of parsed values
        CHECK(is_small(Literal::make_typed<D>("+0004.200")));
        CHECK(Literal::make_typed<D>("+0004.200").lexical_form() == "4.2");
        CHECK(Literal::make_typed<D>("-000" + huge + "000").lexical_form() == "-" + huge);
        CHECK(Literal::make_typed<D>("+000" + small_max_p1).lexical_form() == small_max_p1);
        CHECK(Literal::make_typed<D>("170141183460469231731687303715884105728").lexical_form() == small_max_p1);

        // round trip
        for (auto const &s : {small_max, small_min, small_max_p1, small_min_m1, huge, "-" + huge, long_frac, tiny}) {
            INFO(s);
            CHECK(Literal::make_typed<D>(s).lexical_form() == s);
        }
    }

    SUBCASE("operators") {
        auto const max = Literal::make_typed_from_value<D>(std::numeric_limits<Small>::max());
        auto const min = Literal::make_typed_from_value<D>(std::numeric_limits<Small>::min());
        auto const one = Literal::make_typed_from_value<D>(Small{1});
        auto const two = Literal::make_typed_from_value<D>(Small{2});
        auto const half = Literal::make_typed<D>("0.5");
        auto const big = Literal::make_typed<D>(huge);
        auto const max_p1 = Literal::make_typed<D>(small_max_p1);

        CHECK(is_small(max));
        CHECK(is_small(min));
        CHECK(is_small(one));
        CHECK(is_small(two));
        CHECK(is_small(half));
        CHECK(is_big(big));
        CHECK(is_big(max_p1));

        SUBCASE("small op small stays small") {
            auto const r = two + half;
            CHECK(r.datatype_eq<D>());
            CHECK(is_small(r));
            CHECK(r.lexical_form() == "2.5");
            CHECK(is_small(half - two));
            CHECK((half - two).lexical_form() == "-1.5");
            CHECK(is_small(two * half));
            CHECK((two * half).value<D>() == 1);
            CHECK(is_small(one / two));
            CHECK((one / two).lexical_form() == "0.5");
            CHECK(is_small(-half));
            CHECK((-half).lexical_form() == "-0.5");
        }

        SUBCASE("small op small promotes to big") {
            auto const add = max + one;
            CHECK(add.datatype_eq<D>());
            CHECK(is_big(add));
            CHECK(add.lexical_form() == small_max_p1);
            CHECK(add == max_p1);

            auto const sub = min - one;
            CHECK(sub.datatype_eq<D>());
            CHECK(is_big(sub));
            CHECK(sub.lexical_form() == small_min_m1);

            auto const mul = max * two;
            CHECK(mul.datatype_eq<D>());
            CHECK(is_big(mul));
            CHECK(mul.lexical_form() == "340282366920938463463374607431768211454.0");

            auto const div = max / half;
            CHECK(div.datatype_eq<D>());
            CHECK(is_big(div));
            CHECK(div.lexical_form() == "340282366920938463463374607431768211454.0");

            auto const neg = -min;
            CHECK(neg.datatype_eq<D>());
            CHECK(is_big(neg));
            CHECK(neg.lexical_form() == small_max_p1);

            auto const abs = min.abs();
            CHECK(is_big(abs));
            CHECK(abs.lexical_form() == small_max_p1);

            // precision overflow: the value is small, but the result needs too many digits
            auto const p = Literal::make_typed<D>("1.00000000000000000001");
            CHECK(is_small(p));
            auto const sq = p * p;
            CHECK(is_big(sq));
            CHECK(sq.lexical_form() == "1.0000000000000000000200000000000000000001");

            // scale alignment overflows Small
            auto const t = Literal::make_typed<D>("0.00000000000000000000000000000000000001");
            CHECK(is_small(t));
            auto const sum = max + t;
            CHECK(is_big(sum));
            CHECK(sum.lexical_form() == "170141183460469231731687303715884105727.00000000000000000000000000000000000001");
        }

        SUBCASE("mixed small and big") {
            CHECK((big + one).value<D>() == D::cpp_type{Big{"123456789012345678901234567890123456789012346.6789"}});
            CHECK((one + big).value<D>() == D::cpp_type{Big{"123456789012345678901234567890123456789012346.6789"}});
            CHECK((big - one).value<D>() == D::cpp_type{Big{"123456789012345678901234567890123456789012344.6789"}});
            CHECK((one - big).value<D>() == D::cpp_type{Big{"-123456789012345678901234567890123456789012344.6789"}});
            CHECK((big * two).value<D>() == D::cpp_type{Big{"246913578024691357802469135780246913578024691.3578"}});
            CHECK((big / two).value<D>() == D::cpp_type{Big{"61728394506172839450617283945061728394506172.83945"}});
            CHECK((big * half).value<D>() == D::cpp_type{Big{"61728394506172839450617283945061728394506172.83945"}});
            CHECK((-big).lexical_form() == "-" + huge);
            CHECK((big * big).value<D>() == D::cpp_type{Big{huge} * Big{huge}});
        }

        SUBCASE("big result fitting into small") {
            auto const r = max_p1 - one;
            CHECK(r.datatype_eq<D>());
            CHECK(is_small(r));
            CHECK(r.value<D>() == D::cpp_type{std::numeric_limits<Small>::max()});
            CHECK(r.lexical_form() == small_max);
            CHECK(r == max);
            CHECK(is_small(big - big));
            CHECK((big - big).value<D>() == 0);
            CHECK(is_small(max_p1 / max_p1));
            CHECK(is_small(max_p1 / two));
            CHECK(is_small(max_p1 * half));
            CHECK(is_small(-max_p1));
            CHECK((-max_p1).value<D>() == D::cpp_type{std::numeric_limits<Small>::min()});
            CHECK(is_small(big + (-big)));
            CHECK(is_small((big * two) - big - big));
            auto const lf = Literal::make_typed<D>(long_frac);
            CHECK(is_small(lf - lf));
            CHECK(is_small(lf / lf));
            CHECK((big - big).ebv() == TriBool::False);
            CHECK((max_p1 / max_p1).lexical_form() == "1.0");
        }

        SUBCASE("division by zero") {
            auto const zero = Literal::make_typed_from_value<D>(Small{0});
            CHECK((one / zero).null());
            CHECK((big / zero).null());
            CHECK((big / Literal::make_typed_from_value<D>(Big{0})).null());
        }

        SUBCASE("comparison") {
            CHECK(max.compare(max_p1) == std::partial_ordering::less);
            CHECK(max_p1.compare(max) == std::partial_ordering::greater);
            CHECK(min.compare(Literal::make_typed<D>(small_min_m1)) == std::partial_ordering::greater);
            CHECK(big.compare(one) == std::partial_ordering::greater);
            CHECK(Literal::make_typed<D>(long_frac).compare(half) == std::partial_ordering::less);
            CHECK(max_p1.compare(max + one) == std::partial_ordering::equivalent);
            CHECK(is_small(max_p1 - one));
            CHECK(Literal::make_typed_from_value<D>(Big{"4.2"}).compare(Literal::make_typed_from_value<D>(Small{"4.2"})) == std::partial_ordering::equivalent);
        }

        SUBCASE("comparison with an arithmetic value that is not an int") {
            // the comparison gives the right result, or it does not compile
            auto const less_or_not_comparable = [](auto const &lhs, auto const &rhs) {
                if constexpr (requires { { lhs < rhs } -> std::convertible_to<bool>; }) {
                    return static_cast<bool>(lhs < rhs);
                } else {
                    return true;
                }
            };
            auto const unequal_or_not_comparable = [](auto const &lhs, auto const &rhs) {
                if constexpr (requires { { lhs == rhs } -> std::convertible_to<bool>; }) {
                    return !static_cast<bool>(lhs == rhs);
                } else {
                    return true;
                }
            };
            CHECK(less_or_not_comparable(D::cpp_type{Small{"0.25"}}, 0.5));
            CHECK(unequal_or_not_comparable(D::cpp_type{Small{"705032704"}}, 5'000'000'000LL));
        }
    }

    SUBCASE("to float/double") {
        using F = datatypes::xsd::Float;
        using Dbl = datatypes::xsd::Double;

        for (auto const &s : {std::string{"0.0"}, std::string{"4.5"}, std::string{"-4.2"}, small_max, small_min, tiny,
                              small_max_p1, small_min_m1, long_frac, "-" + long_frac, huge, "-" + huge}) {
            INFO(s);
            auto const lit = Literal::make_typed<D>(s);

            auto const d = lit.cast<Dbl>();
            REQUIRE(d.datatype_eq<Dbl>());
            CHECK(d.value<Dbl>() == std::strtod(s.c_str(), nullptr));

            // huge is out of range for float, which yields +-INF
            auto const f = lit.cast<F>();
            REQUIRE(f.datatype_eq<F>());
            CHECK(f.value<F>() == std::strtof(s.c_str(), nullptr));
        }

        CHECK(std::isinf(Literal::make_typed<D>(huge).cast<F>().value<F>()));
        CHECK(Literal::make_typed<D>(huge).cast<F>().value<F>() > 0);
        CHECK(Literal::make_typed<D>("-" + huge).cast<F>().value<F>() < 0);
        CHECK(Literal::make_typed<D>(small_max_p1).cast<Dbl>().value<Dbl>() == 0x1p127);
    }

    SUBCASE("from float/double") {
        using F = datatypes::xsd::Float;
        using Dbl = datatypes::xsd::Double;

        SUBCASE("fits into small") {
            auto const a = Literal::make_typed_from_value<Dbl>(4.5).cast<D>();
            REQUIRE(a.datatype_eq<D>());
            CHECK(is_small(a));
            CHECK(a.lexical_form() == "4.5");

            auto const b = Literal::make_typed_from_value<Dbl>(-0.1).cast<D>();
            REQUIRE(b.datatype_eq<D>());
            CHECK(is_small(b));
            CHECK(b.value<D>() == D::cpp_type{Small{"-0.1"}});

            auto const c = Literal::make_typed_from_value<F>(4.5f).cast<D>();
            REQUIRE(c.datatype_eq<D>());
            CHECK(is_small(c));
            CHECK(c.lexical_form() == "4.5");

            auto const z = Literal::make_typed_from_value<Dbl>(0.0).cast<D>();
            REQUIRE(z.datatype_eq<D>());
            CHECK(is_small(z));
            CHECK(z.value<D>() == 0);

            auto const e = Literal::make_typed_from_value<Dbl>(1e30).cast<D>();
            REQUIRE(e.datatype_eq<D>());
            CHECK(is_small(e));
            CHECK(e.lexical_form() == "1000000000000000000000000000000.0");

            auto const t = Literal::make_typed_from_value<Dbl>(1e-50).cast<D>();
            REQUIRE(t.datatype_eq<D>());
            CHECK(is_small(t));
            CHECK(t.lexical_form() == tiny);
        }

        SUBCASE("does not fit into small") {
            // values outside of Small's range must produce Big, not an error
            for (double const v : {1e39, -1e39, 1e100, -1e300, std::numeric_limits<double>::max()}) {
                INFO(v);
                auto const lit = Literal::make_typed_from_value<Dbl>(v).cast<D>();
                CHECK(lit.datatype_eq<D>());
                if (!lit.datatype_eq<D>()) {
                    continue;
                }
                CHECK(is_big(lit));
                CHECK(lit.cast<Dbl>().value<Dbl>() == v);
            }

            for (float const v : {std::numeric_limits<float>::max(), -std::numeric_limits<float>::max()}) {
                INFO(v);
                auto const lit = Literal::make_typed_from_value<F>(v).cast<D>();
                CHECK(lit.datatype_eq<D>());
                if (!lit.datatype_eq<D>()) {
                    continue;
                }
                CHECK(is_big(lit));
                CHECK(lit.cast<F>().value<F>() == v);
            }
        }

        SUBCASE("same rule below and above the limit of small") {
            // the cast keeps the shortest text that round-trips or the exact binary value.
            // 1e38 fits into small and 1e39 does not fit, but the cast uses the same rule for the two values.
            auto const below = Literal::make_typed_from_value<Dbl>(1e38).cast<D>();
            auto const above = Literal::make_typed_from_value<Dbl>(1e39).cast<D>();
            REQUIRE(below.datatype_eq<D>());
            REQUIRE(above.datatype_eq<D>());
            INFO("1e38 gives " << below.lexical_form() << ", 1e39 gives " << above.lexical_form());
            bool const below_is_shortest = below == Literal::make_typed<D>("100000000000000000000000000000000000000");
            bool const above_is_shortest = above == Literal::make_typed<D>("1000000000000000000000000000000000000000");
            CHECK(below_is_shortest == above_is_shortest);
        }

        SUBCASE("not representable") {
            CHECK(Literal::make_typed_from_value<Dbl>(std::numeric_limits<double>::infinity()).cast<D>().null());
            CHECK(Literal::make_typed_from_value<Dbl>(-std::numeric_limits<double>::infinity()).cast<D>().null());
            CHECK(Literal::make_typed_from_value<Dbl>(std::numeric_limits<double>::quiet_NaN()).cast<D>().null());
            CHECK(Literal::make_typed_from_value<F>(std::numeric_limits<float>::infinity()).cast<D>().null());
            CHECK(Literal::make_typed_from_value<F>(std::numeric_limits<float>::quiet_NaN()).cast<D>().null());
        }
    }

    SUBCASE("to integer") {
        using I = datatypes::xsd::Integer;
        static constexpr auto int_is_small = [](Literal const &l) { return dtl::holds_alternative<I::cpp_type::small_type>(l.value<I>()); };
        static constexpr auto int_is_big = [](Literal const &l) { return dtl::holds_alternative<I::cpp_type::big_type>(l.value<I>()); };

        auto const a = Literal::make_typed<D>("4.7").cast<I>();
        REQUIRE(a.datatype_eq<I>());
        CHECK(int_is_small(a));
        CHECK(a.lexical_form() == "4");
        CHECK(Literal::make_typed<D>("-4.7").cast<I>().lexical_form() == "-4");

        auto const lf = Literal::make_typed<D>(long_frac).cast<I>();
        REQUIRE(lf.datatype_eq<I>());
        CHECK(int_is_small(lf));
        CHECK(lf.value<I>() == 0);

        auto const mx = Literal::make_typed<D>(small_max).cast<I>();
        REQUIRE(mx.datatype_eq<I>());
        CHECK(int_is_small(mx));
        CHECK(mx.lexical_form() == small_max.substr(0, small_max.size() - 2));

        auto const mp = Literal::make_typed<D>(small_max_p1).cast<I>();
        REQUIRE(mp.datatype_eq<I>());
        CHECK(int_is_big(mp));
        CHECK(mp.lexical_form() == small_max_p1.substr(0, small_max_p1.size() - 2));

        auto const mm = Literal::make_typed<D>(small_min_m1).cast<I>();
        REQUIRE(mm.datatype_eq<I>());
        CHECK(int_is_big(mm));
        CHECK(mm.lexical_form() == small_min_m1.substr(0, small_min_m1.size() - 2));

        // truncation of a Big with fraction
        auto const h = Literal::make_typed<D>("-" + huge).cast<I>();
        REQUIRE(h.datatype_eq<I>());
        CHECK(int_is_big(h));
        CHECK(h.lexical_form() == "-123456789012345678901234567890123456789012345");

        // Big decimal whose integer part fits into Small
        auto const bs = Literal::make_typed<D>("42" + long_frac.substr(1)).cast<I>();
        REQUIRE(bs.datatype_eq<I>());
        CHECK(int_is_small(bs));
        CHECK(bs.value<I>() == 42);
    }

    SUBCASE("from integer") {
        using I = datatypes::xsd::Integer;

        auto const a = Literal::make_typed<I>("42").cast<D>();
        REQUIRE(a.datatype_eq<D>());
        CHECK(is_small(a));
        CHECK(a.lexical_form() == "42.0");

        for (auto const &s : {small_max, small_min}) {
            INFO(s);
            auto const lit = Literal::make_typed<I>(s.substr(0, s.size() - 2)).cast<D>();
            REQUIRE(lit.datatype_eq<D>());
            CHECK(is_small(lit));
            CHECK(lit.lexical_form() == s);
        }

        for (auto const &s : {small_max_p1, small_min_m1, std::string{"123456789012345678901234567890123456789012345.0"}}) {
            INFO(s);
            auto const lit = Literal::make_typed<I>(s.substr(0, s.size() - 2)).cast<D>();
            REQUIRE(lit.datatype_eq<D>());
            CHECK(is_big(lit));
            CHECK(lit.lexical_form() == s);
        }
    }

    SUBCASE("comparison and round with a large exponent gap") {
        // the exponents of the operands differ by about 2^22, but the comparison and round do not compute 10^(2^22).
        // That computation takes about 1 s. A comparison or round without it takes some microseconds.
        using Seconds = std::chrono::duration<double>;
        auto constexpr time_limit = std::chrono::milliseconds{200};

        D::cpp_type const tiny{Small{Int128{1}, 1u << 22}};  // 10^-(2^22)
        D::cpp_type const big{Big{huge}};
        D::cpp_type const tiny_big{Big{boost::multiprecision::pow(BigInt{3}, 128), (1u << 22) + 128}};  // 3^128 * 10^-(2^22 + 128), less than 0.5
        REQUIRE(dtl::holds_alternative<Small>(tiny));
        REQUIRE(dtl::holds_alternative<Big>(big));
        REQUIRE(dtl::holds_alternative<Big>(tiny_big));

        auto start = std::chrono::steady_clock::now();
        auto const tiny_order = D::compare(tiny, big);
        Seconds const tiny_order_time = std::chrono::steady_clock::now() - start;

        start = std::chrono::steady_clock::now();
        auto const big_order = D::compare(big, tiny);
        Seconds const big_order_time = std::chrono::steady_clock::now() - start;

        start = std::chrono::steady_clock::now();
        auto const rounded = D::round(tiny_big);
        Seconds const round_time = std::chrono::steady_clock::now() - start;

        CHECK(std::is_lt(tiny_order));
        CHECK(std::is_gt(big_order));
        REQUIRE(rounded.has_value());
        CHECK(*rounded == 0);

        INFO("compare(tiny, big) took " << tiny_order_time.count() << " s, compare(big, tiny) took " << big_order_time.count()
                                        << " s, round(tiny_big) took " << round_time.count() << " s");
        CHECK(tiny_order_time < time_limit);
        CHECK(big_order_time < time_limit);
        CHECK(round_time < time_limit);
    }
}
