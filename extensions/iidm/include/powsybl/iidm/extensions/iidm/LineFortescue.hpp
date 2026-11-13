/**
 * Copyright (c) 2025, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_LINEFORTESCUE_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_LINEFORTESCUE_HPP

#include <powsybl/iidm/Extension.hpp>

namespace powsybl {

namespace iidm {

class Line;

namespace extensions {

namespace iidm {

class LineFortescue : public Extension {
public:  // Extension
    const std::string& getName() const override;

    const std::type_index& getType() const override;


    LineFortescue(Line& line, double rz, double xz, double g1z, double b1z, double g2z, double b2z, bool openPhaseA, bool openPhaseB, bool openPhaseC);

    /**
     * The zero-sequence resistance of the line
     */
    double getRz() const;
    /**
     * The zero-sequence reactance of the line
     */
    double getXz() const;

    LineFortescue& setRz(double rz);
    LineFortescue& setXz(double xz);

    /**
     * The zero-sequence shunt conductance of side 1 of the line
     */
    double getG1z() const;
    /**
     * The zero-sequence shunt susceptance of side 1 of the line
     */
    double getB1z() const;
    /**
     * The zero-sequence shunt conductance of side 2 of the line
     */
    double getG2z() const;
    /**
     * The zero-sequence shunt susceptance of side 2 of the line
     */
    double getB2z() const;

    LineFortescue& setG1z(double g1z);
    LineFortescue& setB1z(double b1z);
    LineFortescue& setG2z(double g2z);
    LineFortescue& setB2z(double b2z);

    bool isOpenPhaseA() const;
    bool isOpenPhaseB() const;
    bool isOpenPhaseC() const;

    LineFortescue& setOpenPhaseA(bool openPhaseA);
    LineFortescue& setOpenPhaseB(bool openPhaseB);
    LineFortescue& setOpenPhaseC(bool openPhaseC);

private:  // Extension
    void assertExtendable(const stdcxx::Reference<Extendable>& extendable) const override;

    double m_rz;
    double m_xz;

    double m_g1z;
    double m_b1z;
    double m_g2z;
    double m_b2z;

    bool m_openPhaseA;
    bool m_openPhaseB;
    bool m_openPhaseC;
};

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_LINEFORTESCUE_HPP

