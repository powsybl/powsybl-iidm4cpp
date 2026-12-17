/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_LINESEGMENT_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_LINESEGMENT_HPP

#include <powsybl/stdcxx/math.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

/**
 * Represents a line segment defined by its start and end positions.
 * The positions must satisfy the following conditions:
 * - The start and end positions must be valid double values.
 * - The start position must be greater than or equal to 0.
 * - The end position must be less than or equal to 1.
 * - The start position must be less than or equal to the end position.
 */
struct LineSegment {
    double m_start = stdcxx::nan();
    double m_end = stdcxx::nan();

    static const LineSegment& FULL_LINE();

    LineSegment(double start = 0.0, double end = 1.0);
    LineSegment(const LineSegment& lineSegment);
    LineSegment(LineSegment&&) = default;
    LineSegment& operator=(const LineSegment&) = default;

    bool operator==(const LineSegment& otherLineSegment) const;

    ~LineSegment() noexcept = default;

private:
    void checkPositions() const;
};

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_LINESEGMENT_HPP
