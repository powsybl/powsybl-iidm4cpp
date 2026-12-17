/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/extensions/iidm/LineSegment.hpp>

#include <powsybl/stdcxx/format.hpp>

#include <powsybl/PowsyblException.hpp>

#include <cmath>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

LineSegment::LineSegment(double start, double end) :
    m_start(start),
    m_end(end) {
    checkPositions();
}

LineSegment::LineSegment(const LineSegment& lineSegment) : 
    LineSegment(lineSegment.m_start, lineSegment.m_end) {
}

void LineSegment::checkPositions() const {
    if(std::isnan(m_start) || std::isnan(m_end) || m_start<0.0 || m_end>1 || m_start>m_end) {
        throw PowsyblException(stdcxx::format("Invalid line segment : start: %1%, end: %2%.", m_start, m_end));
    }
}

const LineSegment& LineSegment::FULL_LINE() {
    static LineSegment full_line(0.0, 1.0);
    return full_line;
}

bool LineSegment::operator==(const LineSegment& otherLineSegment) const {
    return (m_start==otherLineSegment.m_start && m_end==otherLineSegment.m_end);
}

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl
