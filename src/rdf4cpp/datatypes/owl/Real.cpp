#include "Real.hpp"
#include <rdf4cpp/InvalidNode.hpp>

#include <boost/numeric/conversion/cast.hpp>

namespace rdf4cpp::datatypes::registry {

#ifndef DOXYGEN_PARSER
template<>
capabilities::Default<owl_real>::cpp_type capabilities::Default<owl_real>::from_string(std::string_view s) {
    try {
        return cpp_type{s};
    } catch (std::runtime_error const &e) {
        throw InvalidNode{std::format("{} parsing error: {}", identifier, e.what())};
    }
}

template<>
bool capabilities::Default<owl_real>::serialize_canonical_string(cpp_type const &value, writer::BufWriterParts writer) noexcept {
    // digits = 0 selects max_digits10, so the result round-trips exactly (operator<< would only print 6 digits)
    return writer::write_str(value.str(0), writer);
}

template<>
bool capabilities::Logical<owl_real>::effective_boolean_value(cpp_type const &value) noexcept {
    return value != 0;
}

template<>
std::expected<std::partial_ordering, DynamicError> capabilities::Comparable<owl_real>::compare(cpp_type const &lhs, cpp_type const &rhs) noexcept {
    return order(lhs, rhs);
}

template<>
std::expected<std::strong_ordering, DynamicError> capabilities::Comparable<owl_real>::order(cpp_type const &lhs, cpp_type const &rhs) noexcept {
    if (boost::multiprecision::isnan(lhs) || boost::multiprecision::isnan(rhs)) {
        return std::unexpected(DynamicError::Unsupported); // NaN is not a real number, so no operator applies
    }
    if (lhs < rhs) {
        return std::strong_ordering::less;
    } else if (rhs < lhs) {
        return std::strong_ordering::greater;
    } else {
        return std::strong_ordering::equal;
    }
}

template<>
std::expected<capabilities::Numeric<owl_real>::abs_result_cpp_type, DynamicError> capabilities::Numeric<owl_real>::abs(cpp_type const &operand) noexcept {
    return boost::multiprecision::abs(operand);
}

template<>
std::expected<capabilities::Numeric<owl_real>::round_result_cpp_type, DynamicError> capabilities::Numeric<owl_real>::round(cpp_type const &operand) noexcept {
    return boost::multiprecision::round(operand);
}

template<>
std::expected<capabilities::Numeric<owl_real>::floor_result_cpp_type, DynamicError> capabilities::Numeric<owl_real>::floor(cpp_type const &operand) noexcept {
    return boost::multiprecision::floor(operand);
}

template<>
std::expected<capabilities::Numeric<owl_real>::ceil_result_cpp_type, DynamicError> capabilities::Numeric<owl_real>::ceil(cpp_type const &operand) noexcept {
    return boost::multiprecision::ceil(operand);
}

template<>
std::expected<capabilities::Default<owl_real>::cpp_type, DynamicError> capabilities::Numeric<owl_real>::from_multiplicity(uint64_t multiplicity) noexcept {
    return multiplicity; // any 64bit integer is exactly representable in a IEEE quad float (113 bit mantissa)
}

#endif

template struct LiteralDatatypeImpl<owl_real,
                                    capabilities::Logical,
                                    capabilities::Numeric,
                                    capabilities::Comparable>;

} // rdf4cpp::datatypes::registry
