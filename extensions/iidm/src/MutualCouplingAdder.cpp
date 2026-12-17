/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/extensions/iidm/MutualCouplingAdder.hpp>

#include <powsybl/iidm/extensions/iidm/LineCouplings.hpp>

#include <powsybl/stdcxx/format.hpp>
#include <powsybl/stdcxx/memory.hpp>

#include <powsybl/PowsyblException.hpp>

#include <cmath>
#include <memory>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

MutualCouplingAdder::MutualCouplingAdder(LineCouplings& mutualCouplings) :
    m_mutualCouplings(mutualCouplings) {
}

void MutualCouplingAdder::validate() {
    if(!static_cast<bool>(m_line1) || !static_cast<bool>(m_line2)) {
        throw PowsyblException("Lines must be defined.");
    }
    if (stdcxx::areSame(m_line1.get(), m_line2.get())) {
        throw PowsyblException("Lines must be different.");
    }
    MutualCoupling::checkR(m_r);
    MutualCoupling::checkX(m_x);
}

MutualCoupling& MutualCouplingAdder::add() {
    validate();

    auto mutualCoupling = std::unique_ptr<MutualCoupling>(
        new MutualCoupling(m_line1, m_line2, m_r, m_x, m_line1Segment, m_line2Segment));
    m_mutualCouplings.add(std::move(mutualCoupling));

    return m_mutualCouplings.getMutualCoupling(m_line1, m_line2);
}

MutualCouplingAdder& MutualCouplingAdder::withLine1(Line& line1) {
    m_line1 = line1;
    return *this;
}
MutualCouplingAdder& MutualCouplingAdder::withLine2(Line& line2) {
    m_line2 = line2;
    return *this;
}
MutualCouplingAdder& MutualCouplingAdder::withR(double r) {
    m_r = r;
    return *this;
}
MutualCouplingAdder& MutualCouplingAdder::withX(double x) {
    m_x = x;
    return *this;
}
MutualCouplingAdder& MutualCouplingAdder::withLine1Segment(const LineSegment& segment) {
    m_line1Segment = segment;
    return *this;
}
MutualCouplingAdder& MutualCouplingAdder::withLine2Segment(const LineSegment& segment) {
    m_line2Segment = segment;
    return *this;
}

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl
