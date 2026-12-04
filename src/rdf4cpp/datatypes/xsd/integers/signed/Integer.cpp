#include "Integer.hpp"

#include <stdexcept>

#include <rdf4cpp/InvalidNode.hpp>
#include <rdf4cpp/datatypes/registry/util/CharConvExt.hpp>

#ifndef DOXYGEN_PARSER

namespace rdf4cpp::util {
    static dice::template_library::variant2<Int128, BigInt> select_prec(BigInt i) {
        try {
            return dice::template_library::variant2<Int128, BigInt>{static_cast<Int128>(i)};
        }
        catch (const std::overflow_error&) {
            return dice::template_library::variant2<Int128, BigInt>{std::move(i)};
        }
        catch (const std::range_error&) {
            return dice::template_library::variant2<Int128, BigInt>{std::move(i)};
        }
    }

    template<>
    PrecisionVariant<Int128, BigInt>::PrecisionVariant(BigInt b) : value_(select_prec(std::move(b))) {}
}

#endif

namespace rdf4cpp::datatypes::registry {

#ifndef DOXYGEN_PARSER
template<>
capabilities::Default<xsd_integer>::cpp_type capabilities::Default<xsd_integer>::from_string(std::string_view s) {
    return cpp_type::parse(s, []<typename T>(std::string_view s) {
        return util::from_chars<T, identifier>(s);
    });
}

template<>
bool capabilities::Default<xsd_integer>::serialize_canonical_string(cpp_type const &value, writer::BufWriterParts writer) noexcept {
    return dice::template_library::visit([&](auto const& r) {
        return util::to_chars_canonical(r, writer);
    }, value);
}

template<>
bool capabilities::Logical<xsd_integer>::effective_boolean_value(cpp_type const &value) noexcept {
    return value != 0;
}

template<>
std::expected<capabilities::Numeric<xsd_integer>::add_result_cpp_type, DynamicError> capabilities::Numeric<xsd_integer>::add(cpp_type const &lhs, cpp_type const &rhs) noexcept {
    return lhs.apply_op(rhs, []<typename T>(const T& lhs, const T& rhs, T& r) {
        return rdf4cpp::util::detail::add_checked<rdf4cpp::util::detail::OverflowMode::Checked>(lhs, rhs, r);
    });
}

template<>
std::expected<capabilities::Numeric<xsd_integer>::sub_result_cpp_type, DynamicError> capabilities::Numeric<xsd_integer>::sub(cpp_type const &lhs, cpp_type const &rhs) noexcept {
    return lhs.apply_op(rhs, []<typename T>(const T& lhs, const T& rhs, T& r) {
        return rdf4cpp::util::detail::sub_checked<rdf4cpp::util::detail::OverflowMode::Checked>(lhs, rhs, r);
    });
}

static auto to_decimal(capabilities::Numeric<xsd_integer>::cpp_type const &value) {
    return dice::template_library::visit([]<typename T>(const T& c) {
        return capabilities::Numeric<xsd_integer>::div_result_cpp_type{rdf4cpp::util::BigDecimal<T>{c}};
    }, value);
}

static auto from_decimal(capabilities::Numeric<xsd_integer>::div_result_cpp_type const &value) {
    return dice::template_library::visit([]<typename T>(const T& c) {
        return capabilities::Numeric<xsd_integer>::cpp_type{static_cast<T::UnscaledValue_type>(c)};
    }, value);
}

template<>
std::expected<capabilities::Numeric<xsd_integer>::div_result_cpp_type, DynamicError> capabilities::Numeric<xsd_integer>::div(cpp_type const &lhs, cpp_type const &rhs) noexcept {
    // https://www.w3.org/TR/xpath-functions/#func-numeric-divide
    // integer needs to return decimal on division, decimal handles division by zero and overflow
    return capabilities::Numeric<xsd_decimal>::div(to_decimal(lhs), to_decimal(rhs));
}

template<>
std::expected<capabilities::Numeric<xsd_integer>::mul_result_cpp_type, DynamicError> capabilities::Numeric<xsd_integer>::mul(cpp_type const &lhs, cpp_type const &rhs) noexcept {
    return lhs.apply_op(rhs, []<typename T>(const T& lhs, const T& rhs, T& r) {
        return rdf4cpp::util::detail::mul_checked<rdf4cpp::util::detail::OverflowMode::Checked>(lhs, rhs, r);
    });
}

template<>
std::expected<capabilities::Numeric<xsd_integer>::abs_result_cpp_type, DynamicError> capabilities::Numeric<xsd_integer>::pos(cpp_type const &operand) noexcept {
    return operand;
}

template<>
std::expected<capabilities::Numeric<xsd_integer>::abs_result_cpp_type, DynamicError> capabilities::Numeric<xsd_integer>::neg(cpp_type const &operand) noexcept {
    return mul(operand, cpp_type{cpp_type::small_type{-1}});
}

template<>
std::expected<capabilities::Numeric<xsd_integer>::abs_result_cpp_type, DynamicError> capabilities::Numeric<xsd_integer>::abs(cpp_type const &operand) noexcept {
    if (operand >= 0) {
        return operand;
    } else {
        return neg(operand);
    }
}

template<>
std::expected<capabilities::Numeric<xsd_integer>::round_result_cpp_type, DynamicError> capabilities::Numeric<xsd_integer>::round(cpp_type const &operand) noexcept {
    return operand;
}

template<>
std::expected<capabilities::Numeric<xsd_integer>::floor_result_cpp_type, DynamicError> capabilities::Numeric<xsd_integer>::floor(cpp_type const &operand) noexcept {
    return operand;
}

template<>
std::expected<capabilities::Numeric<xsd_integer>::ceil_result_cpp_type, DynamicError> capabilities::Numeric<xsd_integer>::ceil(cpp_type const &operand) noexcept {
    return operand;
}

template<>
std::expected<capabilities::Default<xsd_integer>::cpp_type, DynamicError> capabilities::Numeric<xsd_integer>::from_multiplicity(uint64_t multiplicity) noexcept {
    return cpp_type{cpp_type::small_type{multiplicity}}; // any 64bit integer is exactly representable in Int128
}

template<>
template<>
capabilities::Subtype<xsd_integer>::super_cpp_type<0> capabilities::Subtype<xsd_integer>::into_supertype(cpp_type const &value) noexcept {
    return to_decimal(value);
}

template<>
template<>
std::expected<capabilities::Subtype<xsd_integer>::cpp_type, DynamicError> capabilities::Subtype<xsd_integer>::from_supertype(super_cpp_type<0> const &value) noexcept {
    return from_decimal(value);
}

template<>
std::partial_ordering capabilities::Comparable<xsd_integer>::compare(cpp_type const &lhs, cpp_type const &rhs) noexcept {
    return lhs <=> rhs;
}

template<>
std::optional<storage::identifier::LiteralID> capabilities::Inlineable<xsd_integer>::try_into_inlined(cpp_type const &value) noexcept {
    if (dice::template_library::holds_alternative<cpp_type::big_type>(value)) {
        return std::nullopt;
    }
    auto const v = dice::template_library::get<cpp_type::small_type>(value);
    if (constexpr auto boundary = 1L << (storage::identifier::LiteralID::width - 1); v >= boundary || v < -boundary) [[unlikely]] {
        return std::nullopt;
    }

    return util::try_pack_integral<storage::identifier::LiteralID>(static_cast<int64_t>(v));
}

template<>
capabilities::Inlineable<xsd_integer>::cpp_type capabilities::Inlineable<xsd_integer>::from_inlined(storage::identifier::LiteralID inlined) noexcept {
    return cpp_type{util::unpack_integral<int64_t>(inlined)};
}
#endif

template struct LiteralDatatypeImpl<xsd_integer,
                                    capabilities::Logical,
                                    capabilities::Numeric,
                                    capabilities::Comparable,
                                    capabilities::Subtype,
                                    capabilities::FixedId,
                                    capabilities::Inlineable>;

}  // namespace rdf4cpp::datatypes::registry
