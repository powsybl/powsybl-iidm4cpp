/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_MUTUALCOUPLING_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_MUTUALCOUPLING_HPP

#include <powsybl/iidm/extensions/iidm/LineSegment.hpp>

#include <powsybl/stdcxx/reference.hpp>

namespace powsybl {

namespace iidm {

class Line;

namespace extensions {

namespace iidm {

/**
 * Models electrical coupling between a pair of Line
 */
class MutualCoupling {
public:
    ~MutualCoupling() noexcept = default;
    MutualCoupling() = delete;
    MutualCoupling(const MutualCoupling&) = default;
    MutualCoupling(MutualCoupling&&) noexcept = default;
    // MutualCoupling& operator=(const MutualCoupling&) = default;
    // MutualCoupling& operator=(MutualCoupling&&) noexcept = default;

    /**
     * Get the first Line
     */
    Line& getLine1() const;
    /**
     * Get the second Line
     */
    Line& getLine2() const;

    /**
     * Get the mutual coupling resistance
     */
    double getR() const;
    /**
     * Set the mutual coupling resistance
     */
    void setR(double r);

    /**
     * Get the mutual coupling reactance
     */
    double getX() const;
    /**
     * Set the mutual coupling reactance
     */
    void setX(double x);

    /**
     * Get the segment (start en end positions) of the mutual coupling on the first line.
     */
    const LineSegment& getLine1Segment() const;
    /**
     * Get the segment (start en end positions) of the mutual coupling on the second line.
     */
    const LineSegment& getLine2Segment() const;

    /**
     * Set the segment of the mutual coupling on the first line
     */
    void setLine1Segment(const LineSegment& lineSegment);
    /**
     * Set the segment of the mutual coupling on the second line
     */
    void setLine2Segment(const LineSegment& lineSegment);

private:
    MutualCoupling(Line& line1, Line& line2, double r, double x, const LineSegment& line1Segment, const LineSegment& line2Segment);
    friend class MutualCouplingAdder;

    static double checkR(double r);
    static double checkX(double x);

    stdcxx::Reference<Line> m_line1;
    stdcxx::Reference<Line> m_line2;

    double m_r = stdcxx::nan();
    double m_x = stdcxx::nan();

    LineSegment m_line1Segment;
    LineSegment m_line2Segment;
};

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_MUTUALCOUPLING_HPP
