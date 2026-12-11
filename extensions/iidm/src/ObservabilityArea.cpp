/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/extensions/iidm/ObservabilityArea.hpp>

#include <powsybl/iidm/Enum.hpp>
#include <powsybl/iidm/VoltageLevel.hpp>

namespace powsybl {

namespace iidm {

namespace Enum {

template <>
const std::initializer_list<std::string>& getNames<extensions::iidm::ObservabilityArea::ObservabilityStatus>() {
    static std::initializer_list<std::string> s_typesNames {
        "OBSERVABLE",
        "NON_OBSERVABLE",
        "BORDER"
    };
    return s_typesNames;
}

}  // namespace Enum

namespace extensions {

namespace iidm {

std::ostream& operator<<(std::ostream& stream, const ObservabilityArea::ObservabilityStatus& value) {
    stream << Enum::toString(value);
    return stream;
}

ObservabilityArea::ObservabilityArea(VoltageLevel& voltageLevel) :
    Extension(voltageLevel) {
}

void ObservabilityArea::assertExtendable(const stdcxx::Reference<Extendable>& extendable) const {
    if (extendable && !stdcxx::isInstanceOf<VoltageLevel>(extendable.get())) {
        throw AssertionError(stdcxx::format("Unexpected extendable type: %1% (%2% expected)", stdcxx::demangle(extendable.get()), stdcxx::demangle<VoltageLevel>()));
    }
}
const std::string& ObservabilityArea::getName() const {
    static std::string s_name = "observabilityArea";
    return s_name;
}

const std::type_index& ObservabilityArea::getType() const {
    static std::type_index s_type = typeid(ObservabilityArea);
    return s_type;
}


ObservabilityArea::AreaCharacteristics::AreaCharacteristics(ObservabilityArea& owner, const Characteristics& characteristics) :
    m_ownerArea(owner),
    m_characteristics(characteristics) {
}

const ObservabilityArea::AreaCharacteristics::Characteristics& ObservabilityArea::AreaCharacteristics::getCharacteristics() const {
    return m_characteristics;
}

unsigned long ObservabilityArea::AreaCharacteristics::getAreaNumber() const {
    return m_characteristics.areaNumber;
}

const ObservabilityArea::ObservabilityStatus& ObservabilityArea::AreaCharacteristics::getStatus() const {
    return m_characteristics.status;
}

ObservabilityArea::NodeBreakerView::NodeBreakerView(ObservabilityArea& owner) :
    m_ownerArea(owner) {
}
ObservabilityArea::BusView::BusView(ObservabilityArea& owner) :
    m_ownerArea(owner) {
}
ObservabilityArea::BusBreakerView::BusBreakerView(ObservabilityArea& owner) :
    BusView(owner) {
}

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

