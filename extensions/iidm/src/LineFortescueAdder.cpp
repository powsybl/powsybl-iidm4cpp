/**
 * Copyright (c) 2025, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/extensions/iidm/LineFortescueAdder.hpp>

#include <powsybl/PowsyblException.hpp>
#include <powsybl/iidm/Line.hpp>
#include <powsybl/iidm/extensions/iidm/LineFortescue.hpp>
#include <powsybl/stdcxx/memory.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

LineFortescueAdder::LineFortescueAdder(Extendable& extendable) :
    ExtensionAdder(extendable) {
}

std::unique_ptr<Extension> LineFortescueAdder::createExtension(Extendable& extendable) const {
    if (stdcxx::isInstanceOf<Line>(extendable)) {
        return stdcxx::make_unique<LineFortescue>(dynamic_cast<Line&>(extendable), m_rz, m_xz, m_g1z, m_b1z, m_g2z, m_b2z, m_openPhaseA, m_openPhaseB, m_openPhaseC);
    }
    throw AssertionError(stdcxx::format("Unexpected extendable type: %1% (%2% expected)", stdcxx::demangle(extendable), stdcxx::demangle<Line>()));
}

LineFortescueAdder& LineFortescueAdder::withRz(double rz) {
    m_rz = rz;
    return *this;
}
LineFortescueAdder& LineFortescueAdder::withXz(double xz) {
    m_xz = xz;
    return *this;
}
LineFortescueAdder& LineFortescueAdder::withG1z(double g1z) {
    m_g1z = g1z;
    return *this;
}
LineFortescueAdder& LineFortescueAdder::withB1z(double b1z) {
    m_b1z = b1z;
    return *this;
}
LineFortescueAdder& LineFortescueAdder::withG2z(double g2z) {
    m_g2z = g2z;
    return *this;
}
LineFortescueAdder& LineFortescueAdder::withB2z(double b2z) {
    m_b2z = b2z;
    return *this;
}
LineFortescueAdder& LineFortescueAdder::withOpenPhaseA(bool openPhaseA){
    m_openPhaseA = openPhaseA;
    return *this;
}
LineFortescueAdder& LineFortescueAdder::withOpenPhaseB(bool openPhaseB){
    m_openPhaseB = openPhaseB;
    return *this;
}
LineFortescueAdder& LineFortescueAdder::withOpenPhaseC(bool openPhaseC){
    m_openPhaseC = openPhaseC;
    return *this;
}

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl
