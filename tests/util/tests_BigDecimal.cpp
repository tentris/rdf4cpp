#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <random>

#include <rdf4cpp/Int128.hpp>
#include <rdf4cpp/Int128Ext.hpp>
#include <rdf4cpp/BigDecimal.hpp>
#include <rdf4cpp/datatypes/registry/util/ConstexprString.hpp>
#include <rdf4cpp/datatypes/registry/util/CharConvExt.hpp>

#include <boost/multiprecision/cpp_bin_float.hpp>

using Dec = rdf4cpp::Decimal128;
using DecI = rdf4cpp::util::BigDecimal<int32_t, uint32_t>;
using RoundingMode = rdf4cpp::util::RoundingMode;

namespace doctest {
    template<> struct StringMaker<rdf4cpp::Int128> {
        static String convert(const rdf4cpp::Int128& value) {
            auto const s = rdf4cpp::to_string(value);
            return doctest::String{s.data(), static_cast<unsigned int>(s.size())};
        }
    };
}
static_assert(!rdf4cpp::util::detail::BoostInteger<rdf4cpp::Int128>);
static_assert(rdf4cpp::util::detail::BoostInteger<boost::multiprecision::checked_cpp_int>);
static_assert(!rdf4cpp::util::detail::BoostInteger<int>);
static_assert(!rdf4cpp::util::detail::BoostInteger<boost::multiprecision::cpp_bin_float_quad>);

TEST_CASE_TEMPLATE("checked arithmetic signed", T, int32_t, int64_t, rdf4cpp::Int128, boost::multiprecision::checked_int256_t) {
    using namespace rdf4cpp::util::detail;

    SUBCASE("add") {
        auto eq = [](auto a, auto b, auto r) {
            T re;
            CHECK(add_checked<OverflowMode::Checked>(T{a}, T{b}, re) == false);
            CHECK(re == T{r});
            CHECK(add_checked<OverflowMode::UndefinedBehavior>(T{a}, T{b}, re) == false);
            CHECK(re == T{r});
        };
        eq(5, 5, 10);
        eq(5, -5, 0);
        [[maybe_unused]] T re = 0;
        CHECK(add_checked<OverflowMode::Checked>(std::numeric_limits<T>::max(), T{1}, re) == true);
    }
    SUBCASE("sub") {
        auto eq = [](auto a, auto b, auto r) {
            T re;
            CHECK(sub_checked<OverflowMode::Checked>(T{a}, T{b}, re) == false);
            CHECK(re == T{r});
            CHECK(sub_checked<OverflowMode::UndefinedBehavior>(T{a}, T{b}, re) == false);
            CHECK(re == T{r});
        };
        eq(5, -5, 10);
        eq(5, 5, 0);
        [[maybe_unused]] T re = 0;
        CHECK(sub_checked<OverflowMode::Checked>(std::numeric_limits<T>::max(), T{-1}, re) == true);
    }
    SUBCASE("mul") {
        auto eq = [](auto a, auto b, auto r) {
            T re;
            CHECK(mul_checked<OverflowMode::Checked>(T{a}, T{b}, re) == false);
            CHECK(re == T{r});
            CHECK(mul_checked<OverflowMode::UndefinedBehavior>(T{a}, T{b}, re) == false);
            CHECK(re == T{r});
        };
        eq(5, 5, 25);
        eq(5, -5, -25);
        [[maybe_unused]] T re = 0;
        CHECK(mul_checked<OverflowMode::Checked>(std::numeric_limits<T>::max(), T{2}, re) == true);
    }
    SUBCASE("pow") {
        auto eq = [](auto a, unsigned int b, auto r) {
            T re;
            CHECK(pow_checked<OverflowMode::Checked>(T{a}, b, re) == false);
            CHECK(re == T{r});
            CHECK(pow_checked<OverflowMode::UndefinedBehavior>(T{a}, b, re) == false);
            CHECK(re == T{r});
        };
        eq(5, 3, 25*5);
        eq(5, 2, 25);
        [[maybe_unused]] T re = 0;
        CHECK(pow_checked<OverflowMode::Checked>(std::numeric_limits<T>::max(), 2, re) == true);
    }
}
TEST_CASE_TEMPLATE("checked arithmetic unsigned", T, uint32_t, uint64_t, rdf4cpp::UInt128, boost::multiprecision::checked_uint256_t) {
    using namespace rdf4cpp::util::detail;

    SUBCASE("add") {
        auto eq = [](auto a, auto b, auto r) {
            T re;
            CHECK(add_checked<OverflowMode::Checked>(T{a}, T{b}, re) == false);
            CHECK(re == T{r});
            CHECK(add_checked<OverflowMode::UndefinedBehavior>(T{a}, T{b}, re) == false);
            CHECK(re == T{r});
        };
        eq(5u, 5u, 10u);
        eq(5u, 10u, 15u);
        [[maybe_unused]] T re = 0;
        CHECK(add_checked<OverflowMode::Checked>(std::numeric_limits<T>::max(), T{1}, re) == true);
    }
    SUBCASE("sub") {
        auto eq = [](auto a, auto b, auto r) {
            T re;
            CHECK(sub_checked<OverflowMode::Checked>(T{a}, T{b}, re) == false);
            CHECK(re == T{r});
            CHECK(sub_checked<OverflowMode::UndefinedBehavior>(T{a}, T{b}, re) == false);
            CHECK(re == T{r});
        };
        eq(5u, 3u, 2u);
        eq(5u, 5u, 0u);
        [[maybe_unused]] T re = 0;
        CHECK(sub_checked<OverflowMode::Checked>(T{0}, std::numeric_limits<T>::max(), re) == true);
    }
    SUBCASE("mul") {
        auto eq = [](auto a, auto b, auto r) {
            T re;
            CHECK(mul_checked<OverflowMode::Checked>(T{a}, T{b}, re) == false);
            CHECK(re == T{r});
            CHECK(mul_checked<OverflowMode::UndefinedBehavior>(T{a}, T{b}, re) == false);
            CHECK(re == T{r});
        };
        eq(5u, 5u, 25u);
        eq(5u, 15u, 5u*15u);
        [[maybe_unused]] T re = 0;
        CHECK(mul_checked<OverflowMode::Checked>(std::numeric_limits<T>::max(), T{2}, re) == true);
    }
    SUBCASE("pow") {
        auto eq = [](auto a, unsigned int b, auto r) {
            T re;
            CHECK(pow_checked<OverflowMode::Checked>(T{a}, b, re) == false);
            CHECK(re == T{r});
            CHECK(pow_checked<OverflowMode::UndefinedBehavior>(T{a}, b, re) == false);
            CHECK(re == T{r});
        };
        eq(5u, 3u, 25u*5u);
        eq(5u, 2u, 25u);
        [[maybe_unused]] T re = 0;
        CHECK(pow_checked<OverflowMode::Checked>(std::numeric_limits<T>::max(), 2, re) == true);
    }
}
TEST_CASE_TEMPLATE("checked casting", T, uint32_t, uint64_t, rdf4cpp::UInt128, boost::multiprecision::checked_uint256_t,
                   int32_t, int64_t, rdf4cpp::Int128, boost::multiprecision::checked_int256_t ) {
    using namespace rdf4cpp::util::detail;

    static constexpr bool sign = std::numeric_limits<T>::is_signed;
    [[maybe_unused]] uint8_t u8 = 0;
    [[maybe_unused]] int8_t i8 = 0;
    [[maybe_unused]] T t{};
    CHECK(cast_checked<OverflowMode::Checked>(T{5}, i8) == false);
    CHECK(i8 == 5);
    CHECK(cast_checked<OverflowMode::Checked>(T{5}, u8) == false);
    CHECK(u8 == 5);
    if constexpr (sign) {
        CHECK(cast_checked<OverflowMode::Checked>(T{-5}, i8) == false);
        CHECK(i8 == -5);
        CHECK(cast_checked<OverflowMode::Checked>(T{-5}, u8) == true);
        CHECK(cast_checked<OverflowMode::Checked>(std::numeric_limits<T>::min(), i8) == true);
        if constexpr (rdf4cpp::IntegralExt<T>) {
            CHECK(cast_checked<OverflowMode::Checked>(std::numeric_limits<typename MakeUnsigned<T>::t>::max(), t) == true);
        }
        else {
            CHECK(cast_checked<OverflowMode::Checked>(std::numeric_limits<typename MakeUnsigned<T>::t>::max(), t) == false);
            CHECK(t == std::numeric_limits<T>::max());
        }
    }
    CHECK(cast_checked<OverflowMode::Checked>(std::numeric_limits<T>::max(), u8) == true);
    CHECK(cast_checked<OverflowMode::Checked>(std::numeric_limits<T>::max(), i8) == true);
    CHECK(cast_checked<OverflowMode::Checked>(std::numeric_limits<uint8_t>::max(), t) == false);
    CHECK(t == std::numeric_limits<uint8_t>::max());
}

TEST_CASE("checked casting boost limits") {
    using namespace rdf4cpp::util::detail;
    namespace mp = boost::multiprecision;
    using rdf4cpp::BigInt;
    using rdf4cpp::Int128;
    using rdf4cpp::UInt128;
    using Boost63 = mp::number<mp::cpp_int_backend<63, 63, mp::signed_magnitude, mp::checked, void>>;

    static constexpr auto castable = []<typename To, typename From>(std::type_identity<To>, std::type_identity<From>) {
        return requires(From const &f, To &t) { cast_checked<OverflowMode::Checked>(f, t); };
    };
    static_assert(castable(std::type_identity<int>{}, std::type_identity<BigInt>{}));
    static_assert(castable(std::type_identity<BigInt>{}, std::type_identity<Int128>{}));
    static_assert(castable(std::type_identity<mp::checked_int256_t>{}, std::type_identity<BigInt>{}));
    static_assert(!castable(std::type_identity<double>{}, std::type_identity<BigInt>{}));
    static_assert(!castable(std::type_identity<BigInt>{}, std::type_identity<double>{}));
    static_assert(!castable(std::type_identity<mp::cpp_bin_float_quad>{}, std::type_identity<BigInt>{}));

    // checks are only done if necessary
    static_assert(!cast_can_overflow<BigInt, Int128> && !cast_can_underflow<BigInt, Int128>);
    static_assert(!cast_can_overflow<BigInt, BigInt> && !cast_can_underflow<BigInt, BigInt>);
    static_assert(!cast_can_overflow<mp::checked_int256_t, UInt128> && !cast_can_underflow<mp::checked_int256_t, UInt128>);
    static_assert(!cast_can_overflow<mp::checked_uint256_t, Int128> && cast_can_underflow<mp::checked_uint256_t, Int128>);
    static_assert(cast_can_overflow<Int128, mp::checked_uint256_t> && !cast_can_underflow<Int128, mp::checked_uint256_t>);
    static_assert(cast_can_overflow<Int128, BigInt> && cast_can_underflow<Int128, BigInt>);
    static_assert(!cast_can_overflow<Boost63, int64_t> && cast_can_underflow<Boost63, int64_t>);
    static_assert(!cast_can_overflow<int64_t, Boost63> && !cast_can_underflow<int64_t, Boost63>);

    // a throw would not be a constant expression
    static_assert([]() {
        int64_t r = 0;
        return cast_checked<OverflowMode::Checked>(std::numeric_limits<mp::checked_int256_t>::max(), r)
               && cast_checked<OverflowMode::Checked>(std::numeric_limits<mp::checked_int256_t>::min(), r)
               && !cast_checked<OverflowMode::Checked>(mp::checked_int256_t{-42}, r) && r == -42;
    }());

    auto ok = []<typename To, typename From>(From const &f, To const &expected) {
        To r{};
        CHECK(cast_checked<OverflowMode::Checked>(f, r) == false);
        CHECK(bool(r == expected));
        r = To{};
        CHECK(cast_checked<OverflowMode::UndefinedBehavior>(f, r) == false);
        CHECK(bool(r == expected));
    };
    auto fail = []<typename To, typename From>(From const &f, std::type_identity<To>) {
        To r{42};
        CHECK(cast_checked<OverflowMode::Checked>(f, r) == true);
        CHECK(bool(r == To{42}));  // result is untouched on failure
    };
    // exact limits of To, and one past them
    auto limits = [&]<typename To, typename From>(std::type_identity<To> to, std::type_identity<From>) {
        From const min{std::numeric_limits<To>::min()};
        From const max{std::numeric_limits<To>::max()};
        ok(min, std::numeric_limits<To>::min());
        ok(max, std::numeric_limits<To>::max());
        fail(From{min - 1}, to);
        fail(From{max + 1}, to);
    };
    auto all_limits = [&]<typename From>(std::type_identity<From> from) {
        limits(std::type_identity<int8_t>{}, from);
        limits(std::type_identity<uint8_t>{}, from);
        limits(std::type_identity<int32_t>{}, from);
        limits(std::type_identity<uint32_t>{}, from);
        limits(std::type_identity<int64_t>{}, from);
        limits(std::type_identity<uint64_t>{}, from);
        limits(std::type_identity<Int128>{}, from);
        limits(std::type_identity<UInt128>{}, from);
        limits(std::type_identity<Boost63>{}, from);
        limits(std::type_identity<mp::checked_int128_t>{}, from);
        limits(std::type_identity<mp::checked_uint128_t>{}, from);
    };
    all_limits(std::type_identity<BigInt>{});
    all_limits(std::type_identity<mp::checked_int256_t>{});
    limits(std::type_identity<mp::checked_int256_t>{}, std::type_identity<BigInt>{});
    limits(std::type_identity<mp::checked_uint256_t>{}, std::type_identity<BigInt>{});

    // builtin -> boost
    ok(std::numeric_limits<Int128>::min(), BigInt{std::numeric_limits<Int128>::min()});
    ok(std::numeric_limits<UInt128>::max(), BigInt{std::numeric_limits<UInt128>::max()});
    ok(std::numeric_limits<int64_t>::max(), Boost63{std::numeric_limits<int64_t>::max()});
    ok(std::numeric_limits<int64_t>::min() + 1, Boost63{std::numeric_limits<int64_t>::min() + 1});
    fail(std::numeric_limits<int64_t>::min(), std::type_identity<Boost63>{});
    fail(std::numeric_limits<uint64_t>::max(), std::type_identity<Boost63>{});
    fail(-1, std::type_identity<mp::checked_uint256_t>{});

    // unbounded -> unbounded
    BigInt const big = mp::pow(BigInt{10}, 100);
    ok(big, big);
    ok(BigInt{-big}, BigInt{-big});
}

constexpr rdf4cpp::Int128 Make128(int64_t h, int64_t l) {
    constexpr rdf4cpp::Int128 p = []() {
        rdf4cpp::Int128 r = 1;
        for (int i = 0; i < std::numeric_limits<int64_t>::digits10; ++i) {
            r *= 10;
        }
        return r;
    }();
    return static_cast<rdf4cpp::Int128>(h) * p + l;
}

TEST_CASE("int128 to_chars") {
    auto tos = [](rdf4cpp::Int128 x) {
        return rdf4cpp::to_string(x);
    };
    CHECK(tos(0) == "0");
    CHECK(tos(std::numeric_limits<rdf4cpp::Int128>::max()) == "170141183460469231731687303715884105727");
    CHECK(tos(std::numeric_limits<rdf4cpp::Int128>::min()) == "-170141183460469231731687303715884105728");
    CHECK(tos(std::numeric_limits<rdf4cpp::Int128>::min()+1) == "-170141183460469231731687303715884105727");
    CHECK(Make128(5000, 5) > std::numeric_limits<uint64_t>::max());
    CHECK(tos(Make128(1, 5)) == "1000000000000000005");
    CHECK(tos(Make128(5001, 5)) == "5001000000000000000005");
    CHECK(tos(Make128(5000, 5)) == "5000000000000000000005");
    CHECK(tos(Make128(5000, 500000)) == "5000000000000000500000");
    CHECK(tos(Make128(-1, -5)) == "-1000000000000000005");
    CHECK(tos(Make128(-5001, -5)) == "-5001000000000000000005");
    CHECK(tos(Make128(-5000, -5)) == "-5000000000000000000005");
    CHECK(tos(Make128(-5000, -500000)) == "-5000000000000000500000");
}

TEST_CASE("int128 from_chars") {
    static constexpr rdf4cpp::datatypes::registry::util::ConstexprString s{"test"};
    CHECK(rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>("0") == 0);
    CHECK(rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>("170141183460469231731687303715884105727") == std::numeric_limits<rdf4cpp::Int128>::max());
    CHECK(rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>("-170141183460469231731687303715884105728") == std::numeric_limits<rdf4cpp::Int128>::min());
    CHECK(rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>("-170141183460469231731687303715884105727") == std::numeric_limits<rdf4cpp::Int128>::min()+1);
    CHECK(rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>("1000000000000000005") == Make128(1, 5));
    CHECK(rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>("5000000000000000000005") == Make128(5000, 5));
    CHECK(rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>("5001000000000000000005") == Make128(5001, 5));
    CHECK(rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>("5000000000000000500000") == Make128(5000, 500000));
    CHECK(rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>("-5001000000000000000005") == Make128(-5001, -5));
    CHECK(rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>("-5000000000000000000005") == Make128(-5000, -5));
    CHECK(rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>("-1000000000000000005") == Make128(-1, -5));
    CHECK(rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>("-5000000000000000500000") == Make128(-5000, -500000));
    auto parse = [](std::string_view str) { return rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>(str); };
    CHECK_THROWS_AS(parse(""), rdf4cpp::InvalidNode);
    CHECK_THROWS_AS(parse("+"), rdf4cpp::InvalidNode);
    CHECK_THROWS_AS(parse("-"), rdf4cpp::InvalidNode);
    CHECK_THROWS_AS(parse("+-5"), rdf4cpp::InvalidNode);
    CHECK_THROWS_AS(parse("-+5"), rdf4cpp::InvalidNode);

    std::random_device rd{};
    std::default_random_engine r{rd()};
    std::uniform_int_distribution<int64_t> d{};
    std::array<char, std::numeric_limits<rdf4cpp::Int128>::digits10 + 2> buff;
    for (int i = 0; i < 100000; ++i) {
        rdf4cpp::Int128 const c = static_cast<rdf4cpp::Int128>(d(r)) << 64 | d(r);
        auto char_res = boost::charconv::to_chars(buff.data(), buff.data() + buff.size(), c);
        CHECK(char_res.ec == std::errc{});
        auto len = char_res.ptr - buff.data();
        CHECK(len >= 0);
        CHECK(len < buff.size());
        CHECK(c == rdf4cpp::datatypes::registry::util::from_chars<rdf4cpp::Int128, s>(std::string_view{buff.data(), static_cast<size_t>(len)}));
    }
}

TEST_CASE("basics") {
    SUBCASE("ctor and compare") {
        static_assert(rdf4cpp::util::BigDecimalBaseType<uint32_t>);
        static_assert(rdf4cpp::util::BigDecimalBaseType<int32_t>);
        static_assert(rdf4cpp::util::BigDecimalBaseType<boost::multiprecision::cpp_int>);
        Dec d{500, 1};
        CHECK_GT(d, Dec{-500, 1});
        CHECK(Dec{-500, 1} < d);
        CHECK(Dec{50, 0} == d);
        CHECK_GT(d, Dec{40, 0});
        CHECK_LT(d, Dec{60, 0});
        CHECK(Dec{40, 0} < d);
        CHECK(Dec{60, 0} > d);
        CHECK_NE(d, Dec{60, 1});

        int32_t m = std::numeric_limits<int32_t>::max();
        CHECK_LT(DecI{m, 5}, DecI{m, 0});
        CHECK_GT(DecI{m, 5}, DecI{0, 0});
        CHECK_GT(DecI{m, 5}, DecI{m, 10});
    }
    SUBCASE("normalize") {
        Dec d{500, 1};
        d.normalize();
        CHECK_EQ(d, Dec{50, 0});
        CHECK_EQ(d.get_exponent(), 0);
        d = Dec{51, 1};
        d.normalize();
        CHECK_EQ(d, Dec{51, 1});
        CHECK_EQ(d.get_exponent(), 1);
    }
}

TEST_CASE("arithmetic") {
    int32_t m = std::numeric_limits<int32_t>::max();
    int32_t mi = std::numeric_limits<int32_t>::min();
    SUBCASE("unary -") {
        CHECK(-Dec{1, 0} == Dec{-1, 0});
        CHECK(-Dec{1, 5} == Dec{-1, 5});
        CHECK(-Dec{-1, 0} == Dec{1, 0});
        CHECK(-Dec{-1, 5} == Dec{1, 5});
        CHECK(!(DecI{mi, 5}.unary_minus_checked()).has_value());
    }
    SUBCASE("+") {
        CHECK((Dec{1, 0} + Dec{2, 0}) == Dec{3, 0});
        CHECK((Dec{100, 1} + Dec{200, 1}) == Dec{300, 1});
        CHECK((Dec{1, 0} + Dec{200, 2}) == Dec{300, 2});
        CHECK((Dec{1, 2} + Dec{2, 0}) == Dec{201, 2});
        CHECK((Dec{1, 0} + Dec{-2, 0}) == Dec{-1, 0});
        CHECK((Dec{1, 0} + Dec{-1, 0}) == Dec{0, 0});
        CHECK((Dec{-1, 0} + Dec{-2, 0}) == Dec{-3, 0});
        CHECK((Dec{2, 0} + Dec{-1, 0}) == Dec{1, 0});
        CHECK((Dec{-1, 0} + Dec{2, 0}) == Dec{1, 0});
        CHECK((Dec{-2, 0} + Dec{1, 0}) == Dec{-1, 0});
        CHECK(!DecI{m, 0}.mul_checked(DecI{m, 0}).has_value());
        Dec d{5, 0};
        d += Dec{5, 1};
        CHECK_EQ(d, Dec{55, 1});
    }
    SUBCASE("-") {
        CHECK((Dec{2, 0} - Dec{1, 0}) == Dec{1, 0});
        CHECK((Dec{200, 1} - Dec{100, 1}) == Dec{100, 1});
        CHECK((Dec{2, 0} - Dec{100, 2}) == Dec{100, 2});
        CHECK((Dec{1, 2} - Dec{-2, 0}) == Dec{201, 2});
        CHECK((Dec{1, 0} - Dec{2, 0}) == Dec{-1, 0});
        CHECK((Dec{1, 0} - Dec{1, 0}) == Dec{0, 0});
        CHECK((Dec{-1, 0} - Dec{2, 0}) == Dec{-3, 0});
        CHECK((Dec{2, 0} - Dec{-1, 0}) == Dec{3, 0});
        CHECK((Dec{-1, 0} - Dec{-2, 0}) == Dec{1, 0});
        CHECK((Dec{-2, 0} - Dec{-1, 0}) == Dec{-1, 0});
        auto v = DecI{-5, 0}.sub_checked(DecI(mi, 0));
        CHECK(v.has_value());
        CHECK_EQ(v.value(), DecI{-5 - mi});
        v = DecI{5, 0}.sub_checked(DecI(mi, 0));
        CHECK(!v.has_value());
        Dec d{5, 0};
        d -= Dec{5, 1};
        CHECK_EQ(d, Dec{45, 1});
    }
    SUBCASE("*") {
        CHECK((Dec{2, 0} * Dec{2, 0}) == Dec{4, 0});
        CHECK((Dec{20, 0} * Dec{20, 0}) == Dec{400, 0});
        CHECK((Dec{2, 1} * Dec{2, 0}) == Dec{4, 1});
        CHECK((Dec{2, 1} * Dec{2, 1}) == Dec{4, 2});
        CHECK((Dec{
                       -2,
                       1,
               } *
               Dec{2, 1}) == Dec{-4, 2});
        CHECK((Dec{2, 1} * Dec{-2, 1}) == Dec{-4, 2});
        CHECK((Dec{-2, 1} * Dec{-2, 1}) == Dec{4, 2});
        CHECK(!DecI{m, 100}.mul_checked(DecI{m, 0}).has_value());
        Dec d{5, 0};
        d *= Dec{5, 1};
        CHECK_EQ(d, Dec{25, 1});
    }
    SUBCASE("/") {
        CHECK((Dec{2, 0} / Dec{2, 0}) == Dec{1, 0});
        CHECK((Dec{-2, 0} / Dec{2, 0}) == Dec{-1, 0});
        CHECK((Dec{2, 0} / Dec{-2, 0}) == Dec{-1, 0});
        CHECK((Dec{-2, 0} / Dec{-2, 0}) == Dec{1, 0});
        CHECK((Dec{1, 0}.div(Dec{3, 0}, 2, RoundingMode::Floor)) == Dec{33, 2});
        CHECK((Dec{1, 0}.div(Dec{3, 0}, 2, RoundingMode::Ceil)) == Dec{34, 2});
        CHECK((Dec{1, 0}.div(Dec{3, 0}, 2, RoundingMode::Round)) == Dec{33, 2});
        CHECK((Dec{2, 0}.div(Dec{3, 0}, 2, RoundingMode::Round)) == Dec{67, 2});
        CHECK((Dec{1, 0}.div(Dec{-3, 0}, 2, RoundingMode::Floor)) == Dec{-34, 2});
        CHECK((Dec{-1, 0}.div(Dec{3, 0}, 0, RoundingMode::Floor)) == Dec{-1, 0});
        // digits stop being added once they do not fit anymore, the last one is still rounded
        CHECK(DecI{1, 0}.div_checked(DecI{3, 0}, 1000, RoundingMode::Floor) == DecI{333333333, 9});
        CHECK(Dec{2, 0}.div_checked(Dec{3, 0}, 1000, RoundingMode::Round) == Dec{"0.66666666666666666666666666666666666667"});
        // divisors close to (or at) the limits of Int128, where |rem| * 10 does not fit
        CHECK(Dec{"20000000000000000000000000000000000000"} / Dec{"30000000000000000000000000000000000000"} == Dec{"0.66666666666666666666"});
        CHECK(Dec{"17014118346046923173168730371588410572"} / Dec{"99999999999999999999999999999999999999"} == Dec{"0.17014118346046923173"});
        CHECK(Dec{1, 0}.div(Dec{std::numeric_limits<rdf4cpp::Int128>::min(), 0}, 20, RoundingMode::Floor) == Dec{-1, 20});
        // rounding the last digit up must not overflow silently
        CHECK(!Dec{"119098828422328462212181112601118874009"}.div_checked(Dec{7, 0}, 1, RoundingMode::Ceil).has_value());
        // scaling to the larger exponent happens in the unscaled type
        CHECK(Dec{1, 0} / Dec{1, 10} == Dec{10000000000, 0});
        CHECK(Dec{1, 0}.div_checked(Dec{1, 0} / Dec{3, 0}, 20) == Dec{"3.00000000000000000003"});
        Dec d{5, 0};
        d /= Dec{2, 0};
        CHECK_EQ(d, Dec{25, 1});
    }
    SUBCASE("DivUnderflowMode") {
        using DivUnderflowMode = rdf4cpp::util::DivUnderflowMode;
        SUBCASE("default is Round") {
            CHECK(DecI{1, 0}.div_checked(DecI{3, 0}, 1000, RoundingMode::Floor) == DecI{1, 0}.div_checked<DivUnderflowMode::Round>(DecI{3, 0}, 1000, RoundingMode::Floor));
            CHECK(Dec{2, 0}.div_checked(Dec{3, 0}, 1000, RoundingMode::Round) == Dec{2, 0}.div_checked<DivUnderflowMode::Round>(Dec{3, 0}, 1000, RoundingMode::Round));
        }
        SUBCASE("exact results are not affected") {
            CHECK(DecI{1, 0}.div_checked<DivUnderflowMode::Error>(DecI{4, 0}, 1000) == DecI{25, 2});
            CHECK(DecI{-1, 0}.div_checked<DivUnderflowMode::Error>(DecI{4, 0}, 1000) == DecI{-25, 2});
            CHECK(DecI{6, 0}.div_checked<DivUnderflowMode::Error>(DecI{3, 0}, 1000) == DecI{2, 0});
            // all digits of the exact result still fit
            CHECK(DecI{1, 0}.div_checked<DivUnderflowMode::Error>(DecI{1024, 0}, 1000) == DecI{9765625, 10});
            CHECK(DecI{1, 0}.div_checked<DivUnderflowMode::Round>(DecI{1024, 0}, 1000) == DecI{9765625, 10});
            CHECK(Dec{1, 0}.div_checked<DivUnderflowMode::Error>(Dec{1, 10}, 1000) == Dec{10000000000, 0});
            CHECK(Dec{0, 0}.div_checked<DivUnderflowMode::Error>(Dec{3, 0}, 1000) == Dec{0, 0});
        }
        SUBCASE("max_scale_increase reached is not an underflow") {
            CHECK(DecI{1, 0}.div_checked<DivUnderflowMode::Error>(DecI{3, 0}, 2, RoundingMode::Floor) == DecI{33, 2});
            CHECK(DecI{1, 0}.div_checked<DivUnderflowMode::Error>(DecI{3, 0}, 2, RoundingMode::Ceil) == DecI{34, 2});
            CHECK(DecI{-1, 0}.div_checked<DivUnderflowMode::Error>(DecI{3, 0}, 0, RoundingMode::Floor) == DecI{-1, 0});
            CHECK(DecI{1, 0}.div_checked<DivUnderflowMode::Error>(DecI{3, 0}, 9, RoundingMode::Floor) == DecI{333333333, 9});
            CHECK(Dec{"20000000000000000000000000000000000000"}.div_checked<DivUnderflowMode::Error>(Dec{"30000000000000000000000000000000000000"}, 20) == Dec{"0.66666666666666666666"});
        }
        SUBCASE("digits that do not fit") {
            // Round: stop adding digits and round the last one
            CHECK(DecI{1, 0}.div_checked<DivUnderflowMode::Round>(DecI{3, 0}, 10, RoundingMode::Floor) == DecI{333333333, 9});
            CHECK(DecI{1, 0}.div_checked<DivUnderflowMode::Round>(DecI{1048576, 0}, 1000, RoundingMode::Floor) == DecI{953674316, 15});
            CHECK(DecI{1, 0}.div_checked<DivUnderflowMode::Round>(DecI{1048576, 0}, 1000, RoundingMode::Ceil) == DecI{953674317, 15});
            CHECK(DecI{-1, 0}.div_checked<DivUnderflowMode::Round>(DecI{3, 0}, 1000, RoundingMode::Trunc) == DecI{-333333333, 9});
            // Error: fail instead
            CHECK(!DecI{1, 0}.div_checked<DivUnderflowMode::Error>(DecI{3, 0}, 10, RoundingMode::Floor).has_value());
            CHECK(!DecI{1, 0}.div_checked<DivUnderflowMode::Error>(DecI{3, 0}, 1000, RoundingMode::Floor).has_value());
            CHECK(!DecI{-1, 0}.div_checked<DivUnderflowMode::Error>(DecI{3, 0}, 1000, RoundingMode::Trunc).has_value());
            CHECK(!DecI{1, 0}.div_checked<DivUnderflowMode::Error>(DecI{-3, 0}, 1000, RoundingMode::Trunc).has_value());
            // terminating, but too many digits
            CHECK(!DecI{1, 0}.div_checked<DivUnderflowMode::Error>(DecI{1048576, 0}, 1000).has_value());
            CHECK(!Dec{2, 0}.div_checked<DivUnderflowMode::Error>(Dec{3, 0}, 1000, RoundingMode::Round).has_value());
            CHECK(!Dec{"20000000000000000000000000000000000000"}.div_checked<DivUnderflowMode::Error>(Dec{"30000000000000000000000000000000000000"}, 1000).has_value());
            CHECK(!Dec{1, 0}.div_checked<DivUnderflowMode::Error>(Dec{1, 0} / Dec{3, 0}, 1000).has_value());
        }
        SUBCASE("overflow is still reported") {
            CHECK(!DecI{std::numeric_limits<int32_t>::min(), 0}.div_checked<DivUnderflowMode::Error>(DecI{-1, 0}, 1000).has_value());
            CHECK(!DecI{std::numeric_limits<int32_t>::min(), 0}.div_checked<DivUnderflowMode::Round>(DecI{-1, 0}, 1000).has_value());
            CHECK(!Dec{"119098828422328462212181112601118874009"}.div_checked<DivUnderflowMode::Error>(Dec{7, 0}, 1, RoundingMode::Ceil).has_value());
            CHECK(Dec{3, 0}.div_checked<DivUnderflowMode::Error>(Dec{0, 0}, 1000).error() == rdf4cpp::util::DecimalError::NotDefined);
        }
    }
    SUBCASE("precision") {
        CHECK(((Dec{1, 0} + Dec{2, 0} + Dec{3, 0}) / Dec{3, 0}) == Dec{2, 0});
    }
    SUBCASE("round") {
        SUBCASE("floor") {
            CHECK(Dec{50, 1}.round(RoundingMode::Floor) == Dec{5, 0});
            CHECK(Dec{51, 1}.round(RoundingMode::Floor) == Dec{5, 0});
            CHECK(Dec{56, 1}.round(RoundingMode::Floor) == Dec{5, 0});
            CHECK(Dec{"-1.6"}.round(RoundingMode::Floor) == Dec{"-2.0"});
            CHECK(Dec{"-1.4"}.round(RoundingMode::Floor) == Dec{"-2.0"});
            CHECK(Dec{"-1.0"}.round(RoundingMode::Floor) == Dec{"-1.0"});
            CHECK(Dec{"0.0"}.round(RoundingMode::Floor) == Dec{"0.0"});
            CHECK(Dec{"-0.5"}.round(RoundingMode::Floor) == Dec{"-1.0"});
            CHECK(Dec{-5, 39}.round(RoundingMode::Floor) == Dec{-1, 0});  // 10^39 does not fit into Int128
        }

        SUBCASE("ceil") {
            CHECK(Dec{50, 1}.round(RoundingMode::Ceil) == Dec{5, 0});
            CHECK(Dec{41, 1}.round(RoundingMode::Ceil) == Dec{5, 0});
            CHECK(Dec{47, 1}.round(RoundingMode::Ceil) == Dec{5, 0});
            CHECK(Dec{"-1.6"}.round(RoundingMode::Ceil) == Dec{"-1.0"});
            CHECK(Dec{"-1.0"}.round(RoundingMode::Ceil) == Dec{"-1.0"});
            CHECK(Dec{"0.0"}.round(RoundingMode::Ceil) == Dec{"0.0"});
            CHECK(Dec{"-1.4"}.round(RoundingMode::Ceil) == Dec{"-1.0"});
            CHECK(Dec{"-0.5"}.round(RoundingMode::Ceil) == Dec{"0.0"});
            CHECK(Dec{"1.01"}.round(RoundingMode::Ceil) == Dec{"2.0"});
            CHECK(Dec{5, 39}.round(RoundingMode::Ceil) == Dec{1, 0});
        }

        SUBCASE("round") {
            CHECK(Dec{50, 1}.round(RoundingMode::Round) == Dec{5, 0});
            CHECK(Dec{51, 1}.round(RoundingMode::Round) == Dec{5, 0});
            CHECK(Dec{48, 1}.round(RoundingMode::Round) == Dec{5, 0});
            CHECK(Dec{549, 2}.round(RoundingMode::Round) == Dec{5, 0});
            CHECK(Dec{450, 2}.round(RoundingMode::Round) == Dec{5, 0});
            CHECK(Dec{5, 0}.round(RoundingMode::Round) == Dec{5, 0});
            CHECK(round(Dec{450, 2}) == Dec{5, 0});
            CHECK(Dec{"-1.6"}.round(RoundingMode::Round) == Dec{"-2.0"});
            // fn:round moves ties towards +inf, see https://www.w3.org/TR/xpath-functions-31/#func-round
            CHECK(Dec{"-1.5"}.round(RoundingMode::Round) == Dec{"-1.0"});
            CHECK(Dec{"-1.51"}.round(RoundingMode::Round) == Dec{"-2.0"});
            CHECK(Dec{"-2.5"}.round(RoundingMode::Round) == Dec{"-2.0"});
            CHECK(Dec{"2.5"}.round(RoundingMode::Round) == Dec{"3.0"});
            CHECK(Dec{"-1.4"}.round(RoundingMode::Round) == Dec{"-1.0"});
            CHECK(Dec{"-1.0"}.round(RoundingMode::Round) == Dec{"-1.0"});
            CHECK(Dec{"0.0"}.round(RoundingMode::Round) == Dec{"0.0"});
            CHECK(Dec{"-0.5"}.round(RoundingMode::Round) == Dec{"0.0"});
            CHECK(Dec{"-0.51"}.round(RoundingMode::Round) == Dec{"-1.0"});
            CHECK(Dec{"-0.4"}.round(RoundingMode::Round) == Dec{"0.0"});
            CHECK(Dec{5, 39}.round(RoundingMode::Round) == Dec{0, 0});
            CHECK(Dec{-5, 39}.round(RoundingMode::Round) == Dec{0, 0});  // -0.5 in the 10^exponent overflow branch
            CHECK(Dec{-6, 39}.round(RoundingMode::Round) == Dec{0, 0});
            CHECK(DecI{2000000000, 10}.round(RoundingMode::Round) == DecI{0, 0});  // 0.2, 10^10 does not fit int32
            CHECK(DecI{-2000000000, 10}.round(RoundingMode::Floor) == DecI{-1, 0});
            CHECK(Dec{5, std::numeric_limits<uint32_t>::max()}.round(RoundingMode::Ceil) == Dec{1, 0});  // must not take forever
        }

        SUBCASE("trunc") {
            CHECK(Dec{50, 1}.round(RoundingMode::Trunc) == Dec{5, 0});
            CHECK(Dec{51, 1}.round(RoundingMode::Trunc) == Dec{5, 0});
            CHECK(Dec{56, 1}.round(RoundingMode::Trunc) == Dec{5, 0});
            CHECK(Dec{"-1.6"}.round(RoundingMode::Trunc) == Dec{"-1.0"});
            CHECK(Dec{"-1.4"}.round(RoundingMode::Trunc) == Dec{"-1.0"});
            CHECK(Dec{"-1.0"}.round(RoundingMode::Trunc) == Dec{"-1.0"});
            CHECK(Dec{"0.0"}.round(RoundingMode::Trunc) == Dec{"0.0"});
        }
    }
    SUBCASE("abs") {
        CHECK(Dec{51, 1}.abs() == Dec{51, 1});
        CHECK(Dec{-51, 1}.abs() == Dec{51, 1});
        CHECK(abs(Dec{-51, 1}) == Dec{51, 1});
    }
    SUBCASE("pow") {
        CHECK(Dec{5, 0}.pow(5) == Dec{3125});
        CHECK(Dec{5, 1}.pow(5) == Dec{"0.03125"});
        CHECK(pow(Dec{5, 1}, 0) == Dec{1});
        CHECK(!DecI{500, 0}.pow_checked(m).has_value());
    }
    SUBCASE("hash") {
        CHECK_EQ(Dec{1, 0}.hash(), Dec{1, 0}.hash());
        CHECK_NE(Dec{1, 0}.hash(), Dec{2, 0}.hash());
        CHECK_NE(Dec{1, 0}.hash(), Dec{1, 1}.hash());
        CHECK_NE(Dec{1, 0}.hash(), Dec{-1, 0}.hash());
        CHECK_EQ(Dec{1, 0}.hash(), Dec{10, 1}.hash());
    }
}

TEST_CASE("conversion") {
    int32_t mini = std::numeric_limits<int32_t>::min();
    SUBCASE("to std::string") {
        CHECK(static_cast<std::string>(Dec{51, 1}) == "5.1");
        CHECK(static_cast<std::string>(Dec{-9514, 2}) == "-95.14");
        CHECK(static_cast<std::string>(Dec{-9514, 0}) == "-9514.0");
        CHECK(static_cast<std::string>(Dec{-9514, 4}) == "-0.9514");
        CHECK(static_cast<std::string>(Dec{-9514, 6}) == "-0.009514");
        CHECK(static_cast<std::string>(Dec{500, 2}) == "5.0");
        CHECK(static_cast<std::string>(Dec{0, 5}) == "0.0");
        CHECK(static_cast<std::string>(Dec{100, 5}) == "0.001");
        CHECK(static_cast<std::string>(Dec{100, 0}) == "100.0");
        CHECK(static_cast<std::string>(DecI{mini, 0}) == std::to_string(mini) + ".0");
    }
    SUBCASE("writing") {
        std::stringstream str{};
        str << Dec{50, 1};
        CHECK_EQ(str.view(), "5.0");
        // uses string conversion, so no more tests here
        str << rdf4cpp::to_string(rdf4cpp::Int128{100});
        CHECK_EQ(str.view(), "5.0100");
    }
    SUBCASE("from double") {
        CHECK(Dec{50.0} == Dec{50, 0});
        CHECK(Dec{-50.5} == Dec{-505, 1});
        CHECK(Dec{5000000000000000000.0} == Dec{5000000000000000000, 0});
        CHECK(Dec{0.0009765625} == Dec{"0.0009765625"});
        CHECK(Dec{1.0} == Dec{1, 0});
        CHECK(Dec{1.2} == Dec{12, 1});  // shortest round-tripping representation, not the exact value of the double
        CHECK(Dec{0.1f} == Dec{1, 1});
        CHECK(Dec{0.1}.add_checked(Dec{1, 0}) == Dec{11, 1});
        CHECK(Dec{1e-300} == Dec{1, 300});
        CHECK_EQ(static_cast<float>(Dec{1.0}), 1.0f);
        CHECK_THROWS_AS([[maybe_unused]] auto _ = Dec(std::numeric_limits<double>::max()), std::overflow_error);
        CHECK(Dec(std::numeric_limits<double>::min()) > Dec(0, 0));
        CHECK(Dec(std::numeric_limits<double>::denorm_min()) > Dec(0, 0));
    }
    SUBCASE("to double") {
        CHECK_EQ(static_cast<double>(Dec{50, 0}), 50.0);
        CHECK_EQ(static_cast<double>(Dec{500, 1}), 50.0);
    }
    SUBCASE("to float") {
        CHECK_EQ(static_cast<float>(Dec{50, 0}), 50.0f);
        CHECK_EQ(static_cast<float>(Dec{500, 1}), 50.0f);
    }
    SUBCASE("from string") {
        CHECK(Dec{"5"} == Dec{5, 0});
        CHECK(Dec{"5."} == Dec{5, 0});
        CHECK(Dec{"5.1"} == Dec{51, 1});
        CHECK(Dec{"54.32"} == Dec{5432, 2});
        CHECK(Dec{".54"} == Dec{54, 2});
        CHECK(Dec{"0005.000"} == Dec{5000, 3});
        CHECK_EQ(Dec{"0005.000"}.get_exponent(), 3);
        CHECK(Dec{"-5"} == Dec{-5, 0});
        CHECK(Dec{"-5."} == Dec{-5, 0});
        CHECK(Dec{"-5.1"} == Dec{-51, 1});
        CHECK(Dec{"-54.32"} == Dec{-5432, 2});
        CHECK(Dec{"-.54"} == Dec{-54, 2});
        CHECK(Dec{"-0005.000"} == Dec{-5000, 3});
        CHECK_EQ(Dec{"-0005.000"}.get_exponent(), 3);
        CHECK(Dec{"0.0"} == Dec{"-0.0"});
        CHECK_THROWS_AS(Dec{"5.5.5"}, rdf4cpp::InvalidNode);
        CHECK_THROWS_AS(Dec{"5.5-5"}, rdf4cpp::InvalidNode);
        CHECK_THROWS_AS(Dec{"5.5+5"}, rdf4cpp::InvalidNode);
        CHECK_THROWS_AS(Dec{""}, rdf4cpp::InvalidNode);
        CHECK_THROWS_AS(Dec{"-"}, rdf4cpp::InvalidNode);
        CHECK_THROWS_AS(Dec{"+"}, rdf4cpp::InvalidNode);
        CHECK_THROWS_AS(Dec{"."}, rdf4cpp::InvalidNode);
        CHECK_THROWS_AS(Dec{"-."}, rdf4cpp::InvalidNode);
        CHECK_THROWS_AS(Dec{"+-5"}, rdf4cpp::InvalidNode);
        // no e notation allowed by rdf (xml) standard
    }
    SUBCASE("from Int128") {
        CHECK(Dec{rdf4cpp::Int128{5}} == Dec{5, 0});
    }
    SUBCASE("to Int128") {
        CHECK(static_cast<rdf4cpp::Int128>(Dec{5, 0}) == rdf4cpp::Int128{5});
        CHECK(static_cast<rdf4cpp::Int128>(Dec{59, 1}) == rdf4cpp::Int128{5});
        if constexpr (std::numeric_limits<rdf4cpp::Int128>::is_bounded) {
            CHECK(static_cast<rdf4cpp::Int128>(Dec{std::numeric_limits<rdf4cpp::Int128>::max(), std::numeric_limits<rdf4cpp::Int128>::digits10}) ==
                  (std::same_as<rdf4cpp::Int128, boost::multiprecision::checked_int128_t> ? rdf4cpp::Int128{3} : rdf4cpp::Int128{1})
            );
        }
    }
}

namespace unbounded_test_util {
    using Big = boost::multiprecision::cpp_int;

    inline Big pow10(uint32_t n) {
        return boost::multiprecision::pow(Big{10}, n);
    }

    // floor(a / b) for b > 0
    inline Big floor_div(Big const &a, Big const &b) {
        Big q = a / b;
        if (a % b != 0 && a < 0)
            --q;
        return q;
    }

    // this is a test, fixing this warning would make the code a lot more complicated
    // => not worth it
#if !defined(__clang__) && defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnrvo"
#endif
    // reference implementation of BigDecimal::round on integers: v * 10^-e rounded to an integer
    inline Big ref_round(Big const &v, uint32_t e, RoundingMode mode) {
        Big const p = pow10(e);
        Big const q = v / p;  // truncated
        Big const r = v % p;  // sign of v
        switch (mode) {
            case RoundingMode::Floor:
                return r < 0 ? Big{q - 1} : q;
            case RoundingMode::Ceil:
                return r > 0 ? Big{q + 1} : q;
            case RoundingMode::Trunc:
                return q;
            case RoundingMode::Round:
                return floor_div(Big{2 * v + p}, Big{2 * p});  // ties towards +inf
        }
        return 0;
    }
#if !defined(__clang__) && defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

    // reference implementation of BigDecimal::operator<=>: a * 10^-ea <=> b * 10^-eb
    inline std::strong_ordering ref_cmp(Big const &a, uint32_t ea, Big const &b, uint32_t eb) {
        uint32_t const e = std::max(ea, eb);
        Big const sa = a * pow10(e - ea);
        Big const sb = b * pow10(e - eb);
        return sa <=> sb;
    }

    template<typename D>
    D make(Big const &v, uint32_t e) {
        return D{static_cast<typename D::UnscaledValue_type>(v), e};
    }

    template<typename D>
    Big unscaled(D const &d) {
        return static_cast<Big>(d.get_unscaled_value());
    }
}  // namespace unbounded_test_util

using DecB = rdf4cpp::util::BigDecimal<boost::multiprecision::checked_cpp_int, uint32_t>;

static_assert(!std::numeric_limits<boost::multiprecision::checked_cpp_int>::is_bounded);

constexpr uint32_t max_exp = std::numeric_limits<uint32_t>::max();

TEST_CASE_TEMPLATE("unbounded round small |value| < 0.5 fast path", D, DecB) {
    using namespace unbounded_test_util;
    // |2 * unscaled| < 8^exponent: no computation of 10^exponent
    SUBCASE("huge exponent - positive") {
        CHECK(D{1, max_exp}.round(RoundingMode::Floor) == D{0, 0});
        CHECK(D{1, max_exp}.round(RoundingMode::Ceil) == D{1, 0});
        CHECK(D{1, max_exp}.round(RoundingMode::Round) == D{0, 0});
        CHECK(D{1, max_exp}.round(RoundingMode::Trunc) == D{0, 0});
        CHECK(D{5, max_exp}.round(RoundingMode::Ceil) == D{1, 0});
        CHECK(D{5, max_exp}.floor() == D{0, 0});
        CHECK(D{5, max_exp}.ceil() == D{1, 0});
        CHECK(D{5, max_exp}.trunc() == D{0, 0});
        CHECK(D{5, max_exp}.round() == D{0, 0});
    }
    SUBCASE("huge exponent - negative") {
        CHECK(D{-1, max_exp}.round(RoundingMode::Floor) == D{-1, 0});
        CHECK(D{-1, max_exp}.round(RoundingMode::Ceil) == D{0, 0});
        CHECK(D{-1, max_exp}.round(RoundingMode::Round) == D{0, 0});
        CHECK(D{-1, max_exp}.round(RoundingMode::Trunc) == D{0, 0});
        CHECK(D{-5, max_exp}.floor() == D{-1, 0});
        CHECK(D{-5, max_exp}.ceil() == D{0, 0});
    }
    SUBCASE("huge exponent - zero") {
        for (auto mode : {RoundingMode::Floor, RoundingMode::Ceil, RoundingMode::Round, RoundingMode::Trunc}) {
            CAPTURE(static_cast<int>(mode));
            CHECK(D{0, max_exp}.round(mode) == D{0, 0});
            CHECK(D{0, max_exp}.round(mode).get_exponent() == 0);
        }
    }
    SUBCASE("result has exponent 0") {
        CHECK(D{1, max_exp}.round(RoundingMode::Ceil).get_exponent() == 0);
        CHECK(D{1, max_exp}.round(RoundingMode::Floor).get_exponent() == 0);
        CHECK(D{-1, max_exp}.round(RoundingMode::Floor).get_exponent() == 0);
        CHECK(D{-1, max_exp}.round(RoundingMode::Ceil).get_exponent() == 0);
        CHECK(unscaled(D{1, max_exp}.round(RoundingMode::Ceil)) == 1);
        CHECK(unscaled(D{-1, max_exp}.round(RoundingMode::Floor)) == -1);
        CHECK(unscaled(D{1, max_exp}.round(RoundingMode::Floor)) == 0);
    }
    SUBCASE("large unscaled value - huge exponent") {
        // 10^1000 * 10^-max_exp, far below 0.5
        D const p = make<D>(pow10(1000), max_exp);
        CHECK(p.round(RoundingMode::Floor) == D{0, 0});
        CHECK(p.round(RoundingMode::Ceil) == D{1, 0});
        CHECK(p.round(RoundingMode::Round) == D{0, 0});
        CHECK(p.round(RoundingMode::Trunc) == D{0, 0});
        D const n = make<D>(-pow10(1000), max_exp);
        CHECK(n.round(RoundingMode::Floor) == D{-1, 0});
        CHECK(n.round(RoundingMode::Ceil) == D{0, 0});
        CHECK(n.round(RoundingMode::Round) == D{0, 0});
        CHECK(n.round(RoundingMode::Trunc) == D{0, 0});
    }
    SUBCASE("large unscaled value - larger exponent") {
        // 10^1000 * 10^-2000 = 10^-1000
        D const p = make<D>(pow10(1000), 2000);
        CHECK(p.round(RoundingMode::Floor) == D{0, 0});
        CHECK(p.round(RoundingMode::Ceil) == D{1, 0});
        CHECK(p.round(RoundingMode::Round) == D{0, 0});
        CHECK(p.round(RoundingMode::Trunc) == D{0, 0});
        CHECK((-p).round(RoundingMode::Floor) == D{-1, 0});
        CHECK((-p).round(RoundingMode::Ceil) == D{0, 0});
    }
}

TEST_CASE_TEMPLATE("unbounded round fast path boundaries", D, DecB) {
    using namespace unbounded_test_util;
    // exponent 1: fast path for |unscaled| <= 3 (2 * 3 = 6 < 8), slow path from 4 on
    SUBCASE("exponent 1") {
        CHECK(D{3, 1}.round(RoundingMode::Round) == D{0, 0});
        CHECK(D{3, 1}.round(RoundingMode::Ceil) == D{1, 0});
        CHECK(D{4, 1}.round(RoundingMode::Round) == D{0, 0});
        CHECK(D{4, 1}.round(RoundingMode::Ceil) == D{1, 0});
        CHECK(D{5, 1}.round(RoundingMode::Round) == D{1, 0});
        CHECK(D{-5, 1}.round(RoundingMode::Round) == D{0, 0});  // ties towards +inf
        CHECK(D{-6, 1}.round(RoundingMode::Round) == D{-1, 0});
        CHECK(D{-3, 1}.round(RoundingMode::Floor) == D{-1, 0});
        CHECK(D{-3, 1}.round(RoundingMode::Ceil) == D{0, 0});
    }
    SUBCASE("exponent 2") {
        // fast path for |unscaled| <= 31 (2 * 31 = 62 < 64)
        CHECK(D{31, 2}.round(RoundingMode::Round) == D{0, 0});
        CHECK(D{32, 2}.round(RoundingMode::Round) == D{0, 0});
        CHECK(D{49, 2}.round(RoundingMode::Round) == D{0, 0});
        CHECK(D{50, 2}.round(RoundingMode::Round) == D{1, 0});
        CHECK(D{-50, 2}.round(RoundingMode::Round) == D{0, 0});
        CHECK(D{-51, 2}.round(RoundingMode::Round) == D{-1, 0});
        CHECK(D{31, 2}.round(RoundingMode::Ceil) == D{1, 0});
        CHECK(D{-31, 2}.round(RoundingMode::Floor) == D{-1, 0});
        CHECK(D{-31, 2}.round(RoundingMode::Trunc) == D{0, 0});
    }
    SUBCASE("exponent 0") {
        // never the fast path (8^0 = 1)
        for (int i = -20; i <= 20; ++i) {
            CAPTURE(i);
            for (auto mode : {RoundingMode::Floor, RoundingMode::Ceil, RoundingMode::Round, RoundingMode::Trunc}) {
                CAPTURE(static_cast<int>(mode));
                CHECK(D{i, 0}.round(mode) == D{i, 0});
            }
        }
    }
    SUBCASE("exhaustive small values against reference") {
        for (uint32_t e = 0; e <= 4; ++e) {
            for (int i = -2100; i <= 2100; ++i) {
                for (auto mode : {RoundingMode::Floor, RoundingMode::Ceil, RoundingMode::Round, RoundingMode::Trunc}) {
                    auto const r = D{i, e}.round(mode);
                    if (unscaled(r) != ref_round(Big{i}, e, mode) || r.get_exponent() != 0) {
                        CAPTURE(i);
                        CAPTURE(e);
                        CAPTURE(static_cast<int>(mode));
                        CHECK(unscaled(r) == ref_round(Big{i}, e, mode));
                        CHECK(r.get_exponent() == 0);
                    }
                }
            }
        }
    }
    SUBCASE("powers of two around the 8^exponent bound") {
        // 2 * unscaled = 2^k for k around 3 * exponent switches between fast and slow path
        for (uint32_t e = 1; e <= 60; ++e) {
            for (uint32_t k = 3 * e - 3; k <= 3 * e + 3; ++k) {
                for (int d = -1; d <= 1; ++d) {
                    Big const u = (Big{1} << k) / 2 + d;
                    if (u == 0)
                        continue;
                    for (Big const &v : {u, Big{-u}}) {
                        for (auto mode : {RoundingMode::Floor, RoundingMode::Ceil, RoundingMode::Round, RoundingMode::Trunc}) {
                            auto const r = make<D>(v, e).round(mode);
                            if (unscaled(r) != ref_round(v, e, mode)) {
                                CAPTURE(e);
                                CAPTURE(k);
                                CAPTURE(d);
                                CAPTURE(static_cast<int>(mode));
                                CHECK(unscaled(r) == ref_round(v, e, mode));
                            }
                        }
                    }
                }
            }
        }
    }
    SUBCASE("values around +-0.5") {
        for (uint32_t e = 1; e <= 80; ++e) {
            Big const half = 5 * pow10(e - 1);
            for (int d = -2; d <= 2; ++d) {
                for (Big const &v : {Big{half + d}, Big{-(half + d)}}) {
                    for (auto mode : {RoundingMode::Floor, RoundingMode::Ceil, RoundingMode::Round, RoundingMode::Trunc}) {
                        auto const r = make<D>(v, e).round(mode);
                        if (unscaled(r) != ref_round(v, e, mode)) {
                            CAPTURE(e);
                            CAPTURE(d);
                            CAPTURE(static_cast<int>(mode));
                            CHECK(unscaled(r) == ref_round(v, e, mode));
                        }
                    }
                }
            }
        }
    }
    SUBCASE("slow path with large exponent") {
        // 2 * unscaled = 2^30000 is not below 8^10000, but still < 0.5 * 10^10000
        Big const u = Big{1} << 29999;
        CHECK(make<D>(u, 10000).round(RoundingMode::Round) == D{0, 0});
        CHECK(make<D>(u, 10000).round(RoundingMode::Ceil) == D{1, 0});
        CHECK(make<D>(u, 10000).round(RoundingMode::Floor) == D{0, 0});
        CHECK(make<D>(-u, 10000).round(RoundingMode::Floor) == D{-1, 0});
        // > 1
        Big const w = Big{1} << 40000;
        for (auto mode : {RoundingMode::Floor, RoundingMode::Ceil, RoundingMode::Round, RoundingMode::Trunc}) {
            CAPTURE(static_cast<int>(mode));
            CHECK(unscaled(make<D>(w, 10000).round(mode)) == ref_round(w, 10000, mode));
            CHECK(unscaled(make<D>(-w, 10000).round(mode)) == ref_round(Big{-w}, 10000, mode));
        }
    }
    SUBCASE("random against reference") {
        std::default_random_engine rng{42};
        std::uniform_int_distribution<uint32_t> bits_d{1, 300};
        std::uniform_int_distribution<uint32_t> exp_d{0, 100};
        std::uniform_int_distribution<uint64_t> limb_d{};
        std::bernoulli_distribution sign_d{};
        for (int i = 0; i < 5000; ++i) {
            uint32_t const bits = bits_d(rng);
            Big v = 0;
            for (uint32_t b = 0; b < bits; b += 64)
                v = (v << 64) | limb_d(rng);
            if (v != 0 && boost::multiprecision::msb(v) + 1 > bits)
                v >>= boost::multiprecision::msb(v) + 1 - bits;
            if (sign_d(rng))
                v = -v;
            uint32_t const e = exp_d(rng);
            for (auto mode : {RoundingMode::Floor, RoundingMode::Ceil, RoundingMode::Round, RoundingMode::Trunc}) {
                auto const r = make<D>(v, e).round(mode);
                if (unscaled(r) != ref_round(v, e, mode)) {
                    CAPTURE(v.str());
                    CAPTURE(e);
                    CAPTURE(static_cast<int>(mode));
                    CHECK(unscaled(r) == ref_round(v, e, mode));
                }
            }
        }
    }
}

TEST_CASE_TEMPLATE("unbounded compare fast path", D, DecB) {
    using namespace unbounded_test_util;
    SUBCASE("huge exponent gap - this has the larger exponent") {
        CHECK(D{1, max_exp} < D{1, 0});
        CHECK(D{1, max_exp} > D{0, 0});
        CHECK(D{1, max_exp} != D{1, 0});
        CHECK((D{1, max_exp} <=> D{1, 0}) == std::strong_ordering::less);
        CHECK((D{-1, max_exp} <=> D{-1, 0}) == std::strong_ordering::greater);
        CHECK(D{-1, max_exp} > D{-1, 0});
        CHECK(D{-1, max_exp} < D{0, 0});
        CHECK(D{7, max_exp} < D{1, max_exp - 1});
        CHECK(D{-7, max_exp} > D{-1, max_exp - 1});
    }
    SUBCASE("huge exponent gap - other has the larger exponent") {
        CHECK((D{1, 0} <=> D{1, max_exp}) == std::strong_ordering::greater);
        CHECK((D{-1, 0} <=> D{-1, max_exp}) == std::strong_ordering::less);
        CHECK(D{1, 0} > D{1, max_exp});
        CHECK(D{-1, 0} < D{-1, max_exp});
        CHECK(D{1, max_exp - 1} > D{7, max_exp});
        CHECK(D{-1, max_exp - 1} < D{-7, max_exp});
    }
    SUBCASE("large unscaled values - huge exponent gap") {
        D const a = make<D>(pow10(1000), max_exp);
        D const b = make<D>(pow10(1000), max_exp - 5000);
        CHECK(a < b);
        CHECK(b > a);
        CHECK(a != b);
        CHECK(-a > -b);
        CHECK(-b < -a);
        CHECK(a < D{1, 0});
        CHECK(-a > D{-1, 0});
    }
    SUBCASE("zero") {
        CHECK(D{0, max_exp} == D{0, 0});
        CHECK(D{0, 0} == D{0, max_exp});
        CHECK((D{0, max_exp} <=> D{0, 0}) == std::strong_ordering::equivalent);
        CHECK(D{0, max_exp} < D{1, max_exp});
        CHECK(D{0, max_exp} > D{-1, max_exp});
        CHECK(D{0, 0} < D{1, max_exp});
        CHECK(D{0, 0} > D{-1, max_exp});
        CHECK(D{1, max_exp} > D{0, 0});
        CHECK(D{-1, max_exp} < D{0, 0});
    }
    SUBCASE("different signs - huge exponents") {
        CHECK(D{-1, 0} < D{1, max_exp});
        CHECK(D{1, 0} > D{-1, max_exp});
        CHECK(D{-1, max_exp} < D{1, 0});
        CHECK(D{1, max_exp} > D{-1, 0});
    }
    SUBCASE("equal values with different exponents (slow path)") {
        CHECK(D{10, 1} == D{1, 0});
        CHECK(D{1, 0} == D{10, 1});
        CHECK(make<D>(pow10(1000), 1000) == D{1, 0});
        CHECK(D{1, 0} == make<D>(pow10(1000), 1000));
        CHECK(make<D>(-pow10(1000), 1000) == D{-1, 0});
        CHECK(make<D>(pow10(1000) * 7, 1003) == D{7, 3});
    }
    SUBCASE("boundaries of the fast path - gap 1") {
        // |t| < 8 is the fast path, 8 and 9 are the slow path
        for (int t = -30; t <= 30; ++t) {
            for (int o = -3; o <= 3; ++o) {
                CAPTURE(t);
                CAPTURE(o);
                CHECK((D{t, 1} <=> D{o, 0}) == ref_cmp(t, 1, o, 0));
                CHECK((D{o, 0} <=> D{t, 1}) == ref_cmp(o, 0, t, 1));
            }
        }
    }
    SUBCASE("values around 10^gap") {
        for (uint32_t gap = 1; gap <= 80; ++gap) {
            for (uint32_t base_e : {0u, 3u, 1000u}) {
                for (int d = -2; d <= 2; ++d) {
                    for (int o : {1, 2, -1, -2}) {
                        Big const t = (o < 0 ? Big{-pow10(gap)} : pow10(gap)) + d;
                        auto const expected = ref_cmp(t, base_e + gap, o, base_e);
                        if ((make<D>(t, base_e + gap) <=> D{o, base_e}) != expected || (D{o, base_e} <=> make<D>(t, base_e + gap)) != ref_cmp(o, base_e, t, base_e + gap)) {
                            CAPTURE(gap);
                            CAPTURE(base_e);
                            CAPTURE(d);
                            CAPTURE(o);
                            CHECK((make<D>(t, base_e + gap) <=> D{o, base_e}) == expected);
                            CHECK((D{o, base_e} <=> make<D>(t, base_e + gap)) == ref_cmp(o, base_e, t, base_e + gap));
                        }
                    }
                }
            }
        }
    }
    SUBCASE("powers of two around the 8^gap bound") {
        for (uint32_t gap = 1; gap <= 60; ++gap) {
            for (uint32_t k = 3 * gap - 3; k <= 3 * gap + 3; ++k) {
                for (int d = -1; d <= 1; ++d) {
                    Big const t = (Big{1} << k) + d;
                    for (Big const &tv : {t, Big{-t}}) {
                        for (int o : {1, -1, 3, -3}) {
                            auto const expected = ref_cmp(tv, gap, o, 0);
                            auto const expected_rev = ref_cmp(o, 0, tv, gap);
                            auto const res = make<D>(tv, gap) <=> D{o, 0};
                            auto const res_rev = D{o, 0} <=> make<D>(tv, gap);
                            if (res != expected || res_rev != expected_rev) {
                                CAPTURE(gap);
                                CAPTURE(k);
                                CAPTURE(d);
                                CAPTURE(o);
                                CHECK(res == expected);
                                CHECK(res_rev == expected_rev);
                            }
                        }
                    }
                }
            }
        }
    }
    SUBCASE("random against reference") {
        std::default_random_engine rng{4711};
        std::uniform_int_distribution<uint32_t> bits_d{1, 300};
        std::uniform_int_distribution<uint32_t> exp_d{0, 100};
        std::uniform_int_distribution<uint64_t> limb_d{};
        std::bernoulli_distribution sign_d{};
        auto rand_big = [&]() {
            uint32_t const bits = bits_d(rng);
            Big v = 0;
            for (uint32_t b = 0; b < bits; b += 64)
                v = (v << 64) | limb_d(rng);
            if (v != 0 && boost::multiprecision::msb(v) + 1 > bits)
                v >>= boost::multiprecision::msb(v) + 1 - bits;
            if (sign_d(rng))
                v = -v;
            return v;
        };
        for (int i = 0; i < 5000; ++i) {
            Big const a = rand_big();
            Big const b = sign_d(rng) ? rand_big() : Big{a * pow10(exp_d(rng) % 10)};  // also generate equal values
            uint32_t const ea = exp_d(rng);
            uint32_t const eb = exp_d(rng);
            auto const res = make<D>(a, ea) <=> make<D>(b, eb);
            auto const res_rev = make<D>(b, eb) <=> make<D>(a, ea);
            auto const expected = ref_cmp(a, ea, b, eb);
            if (res != expected || res_rev != ref_cmp(b, eb, a, ea)) {
                CAPTURE(a.str());
                CAPTURE(ea);
                CAPTURE(b.str());
                CAPTURE(eb);
                CHECK(res == expected);
                CHECK(res_rev == ref_cmp(b, eb, a, ea));
            }
        }
    }
}

TEST_CASE_TEMPLATE("bounded compare and round match reference", D, DecI, Dec) {
    // below_pow_of_base is never used for bounded types, the overflow paths of pow_checked handle large exponents
    using namespace unbounded_test_util;
    SUBCASE("compare") {
        for (uint32_t ea : {0u, 1u, 2u, 5u, 9u, 10u, 11u, 20u, 38u, 39u, 40u, 100u, max_exp}) {
            for (uint32_t eb : {0u, 1u, 2u, 5u, 9u, 10u, 11u, 20u, 38u, 39u, 40u, 100u, max_exp}) {
                if (ea == max_exp || eb == max_exp) {
                    // the reference can not compute 10^max_exp, only use the unit values
                    for (int a : {-1, 0, 1}) {
                        for (int b : {-1, 0, 1}) {
                            auto const res = D{a, ea} <=> D{b, eb};
                            std::strong_ordering expected = std::strong_ordering::equivalent;
                            if (a != b)
                                expected = a <=> b;
                            else if (a != 0 && ea != eb)
                                expected = (ea > eb) == (a > 0) ? std::strong_ordering::less : std::strong_ordering::greater;
                            CAPTURE(a);
                            CAPTURE(ea);
                            CAPTURE(b);
                            CAPTURE(eb);
                            CHECK(res == expected);
                        }
                    }
                    continue;
                }
                for (int a : {-2147483647, -1000000000, -999, -10, -9, -8, -7, -1, 0, 1, 7, 8, 9, 10, 999, 1000000000, 2147483647}) {
                    for (int b : {-2147483647, -10, -1, 0, 1, 10, 2147483647}) {
                        auto const res = D{a, ea} <=> D{b, eb};
                        auto const expected = ref_cmp(a, ea, b, eb);
                        if (res != expected) {
                            CAPTURE(a);
                            CAPTURE(ea);
                            CAPTURE(b);
                            CAPTURE(eb);
                            CHECK(res == expected);
                        }
                    }
                }
            }
        }
    }
    SUBCASE("round") {
        for (uint32_t e : {0u, 1u, 2u, 5u, 9u, 10u, 11u, 20u, 38u, 39u, 40u, 100u}) {
            for (int a : {-2147483647, -1000000000, -500000000, -15, -6, -5, -4, -1, 0, 1, 4, 5, 6, 15, 500000000, 1000000000, 2147483647}) {
                for (auto mode : {RoundingMode::Floor, RoundingMode::Ceil, RoundingMode::Round, RoundingMode::Trunc}) {
                    auto const r = D{a, e}.round(mode);
                    if (unscaled(r) != ref_round(a, e, mode)) {
                        CAPTURE(a);
                        CAPTURE(e);
                        CAPTURE(static_cast<int>(mode));
                        CHECK(unscaled(r) == ref_round(a, e, mode));
                    }
                }
            }
        }
    }
}

TEST_CASE("unbounded matches Decimal128") {
    using namespace unbounded_test_util;
    for (std::string_view s : {"0.0", "1.0", "-1.0", "0.5", "-0.5", "0.4999", "-0.5001", "123.456", "-123.456", "0.000000000000000000000000000000000001", "-0.000000000000000000000000000000000001",
                               "17014118346046923173168730371588410572", "-17014118346046923173168730371588410572", "1.7014118346046923173168730371588410572"}) {
        Dec const d{s};
        DecB const b{s};
        CAPTURE(s);
        for (auto mode : {RoundingMode::Floor, RoundingMode::Ceil, RoundingMode::Round, RoundingMode::Trunc}) {
            CAPTURE(static_cast<int>(mode));
            CHECK(unscaled(d.round(mode)) == unscaled(b.round(mode)));
        }
        for (std::string_view s2 : {"0.0", "1.0", "-1.0", "0.5", "-0.5", "0.000000000000000000000000000000000001", "123.4560"}) {
            CAPTURE(s2);
            CHECK((d <=> Dec{s2}) == (b <=> DecB{s2}));
        }
    }
}
