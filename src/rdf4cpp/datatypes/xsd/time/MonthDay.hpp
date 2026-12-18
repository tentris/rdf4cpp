#ifndef RDF4CPP_MONTHDAY_HPP
#define RDF4CPP_MONTHDAY_HPP

#include <chrono>

#include <rdf4cpp/datatypes/registry/DatatypeMapping.hpp>
#include <rdf4cpp/datatypes/registry/FixedIdMappings.hpp>
#include <rdf4cpp/datatypes/registry/LiteralDatatypeImpl.hpp>
#include <rdf4cpp/Timezone.hpp>
#include <rdf4cpp/datatypes/xsd/time/Date.hpp>

namespace rdf4cpp::datatypes::registry {

#ifndef DOXYGEN_PARSER
template<>
struct DatatypeMapping<xsd_gMonthDay> {
    using cpp_datatype = std::pair<std::chrono::month_day, rdf4cpp::OptionalTimezone>;
};
template<>
struct DatatypeCastSourceMapping<xsd_gMonthDay> {
    using cast_source = xsd::Date;
};


template<>
capabilities::Default<xsd_gMonthDay>::cpp_type capabilities::Default<xsd_gMonthDay>::from_string(std::string_view s);

template<>
bool capabilities::Default<xsd_gMonthDay>::serialize_canonical_string(cpp_type const &value, writer::BufWriterParts writer) noexcept;


template<>
std::expected<std::partial_ordering, DynamicError> capabilities::Comparable<xsd_gMonthDay>::compare(cpp_type const &lhs, cpp_type const &rhs) noexcept;

template<>
std::expected<std::strong_ordering, DynamicError> capabilities::Comparable<xsd_gMonthDay>::order(cpp_type const &lhs, cpp_type const &rhs) noexcept;

template<>
std::optional<storage::identifier::LiteralID> capabilities::Inlineable<xsd_gMonthDay>::try_into_inlined(cpp_type const &value) noexcept;

template<>
capabilities::Inlineable<xsd_gMonthDay>::cpp_type capabilities::Inlineable<xsd_gMonthDay>::from_inlined(storage::identifier::LiteralID inlined) noexcept;

template<>
std::expected<capabilities::CastableFrom<xsd_gMonthDay>::cpp_type, DynamicError> capabilities::CastableFrom<xsd_gMonthDay>::cast_from(cast_source_cpp_type const &value) noexcept;
#endif

extern template struct LiteralDatatypeImpl<xsd_gMonthDay,
                                           capabilities::Comparable,
                                           capabilities::FixedId,
                                           capabilities::Inlineable,
                                           capabilities::CastableFrom>;

}  // namespace rdf4cpp::datatypes::registry

namespace rdf4cpp::datatypes::xsd {

struct GMonthDay : registry::LiteralDatatypeImpl<registry::xsd_gMonthDay,
                                                 registry::capabilities::Comparable,
                                                 registry::capabilities::FixedId,
                                                 registry::capabilities::Inlineable,
                                                 registry::capabilities::CastableFrom> {};

}  // namespace rdf4cpp::datatypes::xsd


namespace rdf4cpp::datatypes::registry::instantiation_detail {

[[maybe_unused]] inline xsd::GMonthDay const xsd_GMonthDay_instance;

}  // namespace rdf4cpp::datatypes::registry::instantiation_detail

#endif  //RDF4CPP_MONTHDAY_HPP
