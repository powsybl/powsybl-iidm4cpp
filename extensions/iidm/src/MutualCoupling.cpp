/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/extensions/iidm/MutualCoupling.hpp>

#include <powsybl/iidm/Line.hpp>

#include <powsybl/stdcxx/format.hpp>

#include <powsybl/PowsyblException.hpp>

#include <cmath>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

MutualCoupling::MutualCoupling(Line& line1, Line& line2, double r, double x, const LineSegment& line1Segment, const LineSegment& line2Segment) :
    m_line1(line1),
    m_line2(line2),
    m_r(r),
    m_x(x),
    m_line1Segment(line1Segment),
    m_line2Segment(line2Segment) {

}

double MutualCoupling::checkR(double r) {
    if(std::isnan(r)) {
        throw PowsyblException("r must be defined.");
    }
    return r;
}
double MutualCoupling::checkX(double x) {
    if(std::isnan(x)) {
        throw PowsyblException("x must be defined."); 
    }
    return x;
}

Line& MutualCoupling::getLine1() const {
    return m_line1.get();
}

Line& MutualCoupling::getLine2() const {
    return m_line2.get();
}

double MutualCoupling::getR() const {
    return m_r;
}

void MutualCoupling::setR(double r) {
    m_r = checkR(r);
}

double MutualCoupling::getX() const {
    return m_x;
}

void MutualCoupling::setX(double x) {
    m_x = checkX(x);
}

const LineSegment& MutualCoupling::getLine1Segment() const {
    return m_line1Segment;
}
const LineSegment& MutualCoupling::getLine2Segment() const {
    return m_line2Segment;
}

void MutualCoupling::setLine1Segment(const LineSegment& lineSegment) {
    m_line1Segment = lineSegment;
}

void MutualCoupling::setLine2Segment(const LineSegment& lineSegment) {
    m_line2Segment = lineSegment;
}


}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl
