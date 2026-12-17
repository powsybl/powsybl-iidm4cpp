/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_MUTUALCOUPLINGADDER_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_MUTUALCOUPLINGADDER_HPP

#include <powsybl/iidm/extensions/iidm/MutualCoupling.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

class LineCouplings;

class MutualCouplingAdder {
public:
    explicit MutualCouplingAdder(LineCouplings& mutualCouplings);

    ~MutualCouplingAdder() noexcept = default;

    MutualCouplingAdder(const MutualCouplingAdder&) = default;
    MutualCouplingAdder(MutualCouplingAdder&&) = default;
    MutualCouplingAdder& operator=(const MutualCouplingAdder&) = delete;
    MutualCouplingAdder& operator=(MutualCouplingAdder&&) = delete;

    MutualCouplingAdder& withLine1(Line& line1);
    MutualCouplingAdder& withLine2(Line& line2);
    MutualCouplingAdder& withR(double r);
    MutualCouplingAdder& withX(double x);
    MutualCouplingAdder& withLine1Segment(const LineSegment& segment);
    MutualCouplingAdder& withLine2Segment(const LineSegment& segment);

    /**
     * Builds the mutual coupling and add it to the LineCouplings
     * @return the added mutual coupling
     */
    MutualCoupling& add();

private:
    void validate();

    LineCouplings& m_mutualCouplings;

    stdcxx::Reference<Line> m_line1;
    stdcxx::Reference<Line> m_line2;

    double m_r = stdcxx::nan();
    double m_x = stdcxx::nan();

    LineSegment m_line1Segment = LineSegment::FULL_LINE();
    LineSegment m_line2Segment = LineSegment::FULL_LINE();
};

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_REFERENCEPRIORITYADDER_HPP