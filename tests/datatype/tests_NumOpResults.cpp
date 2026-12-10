#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include <doctest/doctest.h>
#include <rdf4cpp.hpp>

#include <cmath>
#include <limits>
#include <iostream>

using namespace rdf4cpp;
using namespace datatypes::xsd;
using datatypes::DynamicError;

// https://www.w3.org/TR/xpath-functions/#op.numeric
TEST_SUITE("numeric op results") {
    TEST_CASE("integral") {
        SUBCASE("integer") {
            Integer::cpp_type const zero{0};
            Integer::cpp_type const one{1};

            CHECK(Integer::div(one, zero) == std::unexpected(DynamicError::DivideByZero));
        }

        SUBCASE("decimal") {
            // https://www.w3.org/TR/xpath-functions/#op.numeric

            Decimal::cpp_type const zero{Decimal::cpp_type::small_type{0}};
            Decimal::cpp_type const one{Decimal::cpp_type::small_type{1}};
            Decimal::cpp_type const three{Decimal::cpp_type::small_type{3}};
            Decimal::cpp_type const min{std::numeric_limits<Decimal::cpp_type::big_type>::min()};
            Decimal::cpp_type const max{std::numeric_limits<Decimal::cpp_type::big_type>::max()};
            Decimal::cpp_type const big_number{Decimal::cpp_type::small_type{"100000000000"}};

            // "If the number of digits in the mathematical result exceeds the number of digits
            // that the implementation retains for that operation, the result is truncated or rounded in an ·implementation-defined· manner."
            if (max != 0) {  // if max == 0 -> unlimited
                auto r = Decimal::div(one, three);
                CHECK(r.has_value());
                CHECK(r.value() > zero);
                CHECK(r.value() < one);
            }

            // "For xs:decimal operations, overflow behavior must raise a dynamic error [err:FOAR0002]."
            if (max != 0) {  // if max == 0 -> unlimited
                CHECK(Decimal::add(max, max) == std::unexpected(DynamicError::OverOrUnderFlow));
                CHECK(Decimal::sub(max, Decimal::neg(max).value()) == std::unexpected(DynamicError::OverOrUnderFlow));
                CHECK(Decimal::mul(max, big_number) == std::unexpected(DynamicError::OverOrUnderFlow));
                CHECK(Decimal::div(max, Decimal::div(one, big_number).value()) == std::unexpected(DynamicError::OverOrUnderFlow));
            }

            // "On underflow, 0.0 must be returned."
            /*
             * XPath (and by extension SPARQL) do not define underflow themselves.
             * But from how they use it, (see https://www.w3.org/TR/xpath-functions/#op.numeric ) it seems, they understand it the same as it is used in IEEE floats.
             * And for these ( https://ieeemilestones.ethw.org/w/images/5/54/Handbook_Floating_Point_Chapter_3.pdf page 31)
             * underflow occurs if the absolute of the result is not 0 but smaller than the smallest representable value.
             */
            if (min != 0) {  // if min == 0 -> unlimited
                CHECK(Decimal::div(one, max) == zero);
            }

            // https://www.w3.org/TR/xpath-functions/#func-numeric-divide
            // "A dynamic error is raised [err:FOAR0001] for xs:decimal and xs:integer operands, if the divisor is (positive or negative) zero."
            CHECK(Decimal::div(one, zero) == std::unexpected(DynamicError::DivideByZero));
        }
    }

    TEST_CASE("decimal multiplication with underflow gives zero") {
        // https://www.w3.org/TR/xpath-functions-31/#op.numeric
        // "On underflow, 0.0 must be returned."
        // the exponent is a uint32_t, so the smallest positive decimal is 10^-(2^32 - 1).
        // each comparison has a second pair of parentheses, so that doctest does not print an operand with 2^31 digits.
        using S = Decimal::cpp_type::small_type;
        uint32_t const half = uint32_t{1} << 31;
        uint32_t const emax = std::numeric_limits<uint32_t>::max();
        Decimal::cpp_type const zero{S{0}};
        Decimal::cpp_type const tiny{S{1, half}};  // 0.1 squared 31 times
        Decimal::cpp_type const smallest{S{1, emax}};

        // the exact product 10^-(2^32) is not 0, but it is smaller than the smallest positive decimal
        auto const product = Decimal::mul(tiny, tiny);
        CHECK_FALSE((product == std::unexpected(DynamicError::OverOrUnderFlow)));
        CHECK((product == zero));
        CHECK((Decimal::mul(Decimal::neg(tiny).value(), tiny) == zero));
        CHECK((Decimal::mul(smallest, smallest) == zero));

        // the exact product is the smallest positive decimal
        CHECK((Decimal::mul(tiny, Decimal::cpp_type{S{1, half - 1}}) == smallest));
        CHECK((Decimal::mul(Decimal::cpp_type{S{2, half}}, Decimal::cpp_type{S{5, half}}) == smallest));
    }

    // checking for required IEEE conformance, realistically all compilers will fulfill this
    TEST_CASE("floating") {
        Float::cpp_type const zero{0.f};
        Float::cpp_type const one{1.f};
        Float::cpp_type const two{2.f};
        Float::cpp_type const min{std::numeric_limits<Float::cpp_type>::min()};
        Float::cpp_type const max{std::numeric_limits<Float::cpp_type>::max()};
        Float::cpp_type const inf{std::numeric_limits<Float::cpp_type>::infinity()};
        Float::cpp_type const nan{std::numeric_limits<Float::cpp_type>::quiet_NaN()};

        auto const correct_overflow_res = [&](auto const value) {
            return value == max || value == inf;
        };

        auto const correct_underflow_res = [&](auto const value) {
            return value == -one || std::fpclassify(value) == FP_SUBNORMAL;
        };

        // https://www.w3.org/TR/xpath-functions/#func-numeric-add
        CHECK(correct_overflow_res(Float::add(max, one)));
        CHECK(Float::add(inf, one) == inf);
        CHECK(Float::add(-inf, one) == -inf);
        CHECK(Float::add(inf, inf) == inf);
        CHECK(Float::add(-inf, -inf) == -inf);
        CHECK(std::isnan(Float::add(-inf, inf).value()));
        CHECK(std::isnan(Float::add(inf, -inf).value()));
        CHECK(std::isnan(Float::add(nan, one).value()));

        // https://www.w3.org/TR/xpath-functions/#func-numeric-subtract
        CHECK(correct_underflow_res(Float::sub(min, one).value()));
        CHECK(Float::sub(one, inf) == -inf);
        CHECK(Float::sub(one, -inf) == inf);
        CHECK(std::isnan(Float::sub(inf, inf).value()));
        CHECK(std::isnan(Float::sub(-inf, -inf).value()));
        CHECK(Float::sub(inf, -inf) == inf);
        CHECK(Float::sub(-inf, inf) == -inf);
        CHECK(std::isnan(Float::sub(nan, one).value()));

        // https://www.w3.org/TR/xpath-functions/#func-numeric-multiply
        CHECK(correct_overflow_res(Float::mul(max, two)));
        CHECK(std::isnan(Float::mul(inf, zero).value()));
        CHECK(std::isnan(Float::mul(zero, inf).value()));
        CHECK(Float::mul(one, inf) == inf);
        CHECK(Float::mul(-inf, one) == -inf);
        CHECK(std::isnan(Float::mul(nan, one).value()));

        // https://www.w3.org/TR/xpath-functions/#func-numeric-divide
        CHECK(Float::div(one, zero) == inf);
        CHECK(Float::div(-one, zero) == -inf);
        CHECK(std::isnan(Float::div(zero, zero).value()));
        CHECK(std::isnan(Float::div(inf, inf).value()));
        CHECK(std::isnan(Float::div(-inf, -inf).value()));
        CHECK(std::isnan(Float::div(-inf, inf).value()));
        CHECK(std::isnan(Float::div(inf, -inf).value()));
        CHECK(std::isnan(Float::div(nan, one).value()));
    }
}
