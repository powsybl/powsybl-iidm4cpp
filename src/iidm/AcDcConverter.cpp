/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/AcDcConverter.hpp>

#include <powsybl/iidm/DroopCurveAdder.hpp>
#include <powsybl/iidm/Enum.hpp>
#include <powsybl/iidm/Network.hpp>
#include <powsybl/iidm/ValidationUtils.hpp>

namespace powsybl {

namespace iidm {

AcDcConverter::AcDcConverter(unsigned long variantArraySize,
                    double idleLoss, double switchingLoss, double resistiveLoss, 
                    const stdcxx::Reference<Terminal>& pccTerminal, const AcDcConverter::ControlMode& controlMode,
                    double targetP, double targetVdc, double minP, double maxP) :
    m_idleLoss(idleLoss),
    m_switchingLoss(switchingLoss),
    m_resistiveLoss(resistiveLoss),
    m_pccRegulatingTerminal(pccTerminal),
    m_controlMode(variantArraySize, controlMode),
    m_targetP(variantArraySize, targetP),
    m_targetVdc(variantArraySize, targetVdc),
    m_minP(minP),
    m_maxP(maxP) {
    if(static_cast<bool>(m_pccRegulatingTerminal)) {
        m_pccRegulatingTerminal.get().registerReferrer(*this);
    }
}

const Network& AcDcConverter::getNetwork() const {
    return Connectable::getNetwork();
}
Network& AcDcConverter::getNetwork() {
    return Connectable::getNetwork();
}
const Network& AcDcConverter::getParentNetwork() const {
    return Connectable::getParentNetwork();
}
Network& AcDcConverter::getParentNetwork() {
    return Connectable::getParentNetwork();
}

void AcDcConverter::allocateVariantArrayElement(const std::set<unsigned long>& indexes, unsigned long sourceIndex) {
    Identifiable::allocateVariantArrayElement(indexes, sourceIndex);
    for (unsigned long terminalIndex = 0 ; terminalIndex < getTerminalsCount(); terminalIndex++) {
        Connectable::getTerminal(terminalIndex).allocateVariantArrayElement(indexes, sourceIndex);
    }
    for (unsigned long dcterminalIndex = 0 ; dcterminalIndex < getDcTerminalsCount(); dcterminalIndex++) {
        DcConnectable::getDcTerminal(dcterminalIndex).allocateVariantArrayElement(indexes, sourceIndex);
    }
    for (unsigned long index : indexes) {
        m_controlMode[index] = m_controlMode[sourceIndex];
        m_targetP[index] = m_targetP[sourceIndex];
        m_targetVdc[index] = m_targetVdc[sourceIndex];
    }
}

void AcDcConverter::deleteVariantArrayElement(unsigned long index) {
    Identifiable::deleteVariantArrayElement(index);
    for (unsigned long terminalIndex = 0 ; terminalIndex < getTerminalsCount(); terminalIndex++) {
        Connectable::getTerminal(terminalIndex).deleteVariantArrayElement(index);
    }
    for (unsigned long dcterminalIndex = 0 ; dcterminalIndex < getDcTerminalsCount(); dcterminalIndex++) {
        DcConnectable::getDcTerminal(dcterminalIndex).deleteVariantArrayElement(index);
    }
}

void AcDcConverter::extendVariantArraySize(unsigned long initVariantArraySize, unsigned long number, unsigned long sourceIndex) {
    Identifiable::extendVariantArraySize(initVariantArraySize, number, sourceIndex);
    for (unsigned long terminalIndex = 0 ; terminalIndex < getTerminalsCount(); terminalIndex++) {
        Connectable::getTerminal(terminalIndex).extendVariantArraySize(initVariantArraySize, number, sourceIndex);
    }
    for (unsigned long dcterminalIndex = 0 ; dcterminalIndex < getDcTerminalsCount(); dcterminalIndex++) {
        DcConnectable::getDcTerminal(dcterminalIndex).extendVariantArraySize(initVariantArraySize, number, sourceIndex);
    }

    m_controlMode.resize(m_controlMode.size() + number, m_controlMode[sourceIndex]);
    m_targetP.resize(m_targetP.size() + number, m_targetP[sourceIndex]);
    m_targetVdc.resize(m_targetVdc.size() + number, m_targetVdc[sourceIndex]);
}

void AcDcConverter::reduceVariantArraySize(unsigned long number) {
    Identifiable::reduceVariantArraySize(number);
    for (unsigned long terminalIndex = 0 ; terminalIndex < getTerminalsCount(); terminalIndex++) {
        Connectable::getTerminal(terminalIndex).reduceVariantArraySize(number);
    }
    for (unsigned long dcterminalIndex = 0 ; dcterminalIndex < getDcTerminalsCount(); dcterminalIndex++) {
        DcConnectable::getDcTerminal(dcterminalIndex).reduceVariantArraySize(number);
    }

    m_controlMode.resize(m_controlMode.size() - number);
    m_targetP.resize(m_targetP.size() - number);
    m_targetVdc.resize(m_targetVdc.size() - number);
}

void AcDcConverter::onReferencedRemoval(Terminal& /*removedReference*/) {
    logging::Logger& logger = logging::LoggerFactory::getLogger<AcDcConverter>();

    if(static_cast<bool>(m_pccRegulatingTerminal)) {
        logger.warn(stdcxx::format("Connectable %1% was a regulating terminal for (%2%). Regulation is deactivated",
                        m_pccRegulatingTerminal.get().getConnectable().get().getId(), getId()));
        m_pccRegulatingTerminal = stdcxx::Reference<Terminal>();
    }
    m_controlMode.assign(m_controlMode.size(), ControlMode::V_DC);
}
void AcDcConverter::onReferencedReplacement(Terminal& /*oldReference*/, Terminal& newReference) {
    checkAcDcConverterPccTerminal(*this, stdcxx::ref(newReference), getTerminal1().getVoltageLevel());
    m_pccRegulatingTerminal = newReference;
    newReference.registerReferrer(*this);
}

const Terminal& AcDcConverter::getTerminal1() const {
    return Connectable::getTerminal(0);
}

Terminal& AcDcConverter::getTerminal1() {
    return Connectable::getTerminal(0);
}

stdcxx::CReference<Terminal> AcDcConverter::getTerminal2() const {
    if(getTerminalsCount()>1) {
        return stdcxx::cref(Connectable::getTerminal(1));
    }
    return stdcxx::CReference<Terminal>();
}

stdcxx::Reference<Terminal> AcDcConverter::getTerminal2() {
    if(getTerminalsCount()>1) {
        return stdcxx::ref(Connectable::getTerminal(1));
    }
    return stdcxx::Reference<Terminal>();
}

const Terminal& AcDcConverter::getTerminal(const TerminalNumber& terminalNumber) const {
    switch (terminalNumber) {
        case TerminalNumber::ONE:
            return getTerminal1();

        case TerminalNumber::TWO: {
            auto terminal2Ref = getTerminal2();
            if(!terminal2Ref) {
                throw PowsyblException(stdcxx::format("AC/DC Converter '%1%' does not have a second AC Terminal", getId()));
            }
            return terminal2Ref.get();
        }

        case TerminalNumber::UNDEFINED:
        default:
            throw AssertionError(stdcxx::format("Unexpected TerminalNumber value: %1%", terminalNumber));
    }
}

Terminal& AcDcConverter::getTerminal(const TerminalNumber& terminalNumber) {
    return const_cast<Terminal&>(static_cast<const AcDcConverter*>(this)->getTerminal(terminalNumber));
}

const DcTerminal& AcDcConverter::getDcTerminal1() const {
    return DcConnectable::getDcTerminal(0);
}

DcTerminal& AcDcConverter::getDcTerminal1() {
    return DcConnectable::getDcTerminal(0);
}

const DcTerminal& AcDcConverter::getDcTerminal2() const {
    return DcConnectable::getDcTerminal(1);
}

DcTerminal& AcDcConverter::getDcTerminal2() {
    return DcConnectable::getDcTerminal(1);
}

const DcTerminal& AcDcConverter::getDcTerminal(const TerminalNumber& terminalNumber) const {
    switch (terminalNumber) {
        case TerminalNumber::ONE:
            return getDcTerminal1();

        case TerminalNumber::TWO:
            return getDcTerminal2();

        case TerminalNumber::UNDEFINED:
        default:
            throw AssertionError(stdcxx::format("Unexpected TerminalNumber value: %1%", terminalNumber));
    }
}

DcTerminal& AcDcConverter::getDcTerminal(const TerminalNumber& terminalNumber) {
    return const_cast<DcTerminal&>(static_cast<const AcDcConverter*>(this)->getDcTerminal(terminalNumber));
}

TerminalNumber AcDcConverter::getTerminalNumber(const Terminal& terminal) const {
    if (stdcxx::areSame(getTerminal1(), terminal)) {
        return TerminalNumber::ONE;
    }
    
    auto terminal2Ref = getTerminal2();
    if(static_cast<bool>(terminal2Ref) && stdcxx::areSame(terminal2Ref.get(), terminal)) {
        return TerminalNumber::TWO;
    }
    
    throw PowsyblException(stdcxx::format("The terminal is not connected to this AC/DC Converter"));
    return TerminalNumber::UNDEFINED;
}

TerminalNumber AcDcConverter::getTerminalNumber(const DcTerminal& terminal) const {
    if (stdcxx::areSame(terminal, getDcTerminal1())) {
        return TerminalNumber::ONE;
    } else if (stdcxx::areSame(terminal, getDcTerminal2())) {
        return TerminalNumber::TWO;
    }

    throw AssertionError("The DC terminal is not connected to this AC/DC Converter");
    return TerminalNumber::UNDEFINED;
}


AcDcConverter& AcDcConverter::setIdleLoss(double idleLoss) {
    checkDoubleParamPositive(*this, idleLoss, "idleLoss");
    m_idleLoss = idleLoss;
    return *this;
}

double AcDcConverter::getIdleLoss() const {
    return m_idleLoss;
}

AcDcConverter& AcDcConverter::setSwitchingLoss(double switchingLoss) {
    checkDoubleParamPositive(*this, switchingLoss, "switchingLoss");
    m_switchingLoss = switchingLoss;
    return *this;
}

double AcDcConverter::getSwitchingLoss() const {
    return m_switchingLoss;
}

AcDcConverter& AcDcConverter::setResistiveLoss(double resistiveLoss) {
    checkDoubleParamPositive(*this, resistiveLoss, "resistiveLoss");
    m_resistiveLoss = resistiveLoss;
    return *this;
}

double AcDcConverter::getResistiveLoss() const {
    return m_resistiveLoss;
}

AcDcConverter& AcDcConverter::setPccTerminal(const stdcxx::Reference<Terminal>& pccTerminal) {
    checkAcDcConverterPccTerminal(*this, pccTerminal, getTerminal1().getVoltageLevel());

    if(static_cast<bool>(m_pccRegulatingTerminal)) {
        m_pccRegulatingTerminal.get().unregisterReferrer(*this);
        m_pccRegulatingTerminal = stdcxx::Reference<Terminal>();
    }
    if(static_cast<bool>(pccTerminal)) {
        m_pccRegulatingTerminal = pccTerminal;
        m_pccRegulatingTerminal.get().registerReferrer(*this);
    }

    return *this;
}

const Terminal& AcDcConverter::getPccTerminal() const {
    return (static_cast<bool>(m_pccRegulatingTerminal)) ? m_pccRegulatingTerminal.get() : getTerminal1();
}

Terminal& AcDcConverter::getPccTerminal() {
    return (static_cast<bool>(m_pccRegulatingTerminal)) ? m_pccRegulatingTerminal.get() : getTerminal1();
}

AcDcConverter& AcDcConverter::setControlMode(const ControlMode& controlMode) {
    Network& n = getNetwork();
    checkAcDcConverterControl(*this, controlMode, getTargetP(), getTargetVdc(), n.getMinimumValidationLevel());
    m_controlMode[n.getVariantIndex()] = controlMode;
    n.invalidateValidationLevel();
    return *this;
}

const AcDcConverter::ControlMode& AcDcConverter::getControlMode() const {
    return m_controlMode.at(getNetwork().getVariantIndex());
}

AcDcConverter& AcDcConverter::setTargetP(double targetP) {
    Network& n = getNetwork();
    checkAcDcConverterControl(*this, getControlMode(), targetP, getTargetVdc(), n.getMinimumValidationLevel());
    m_targetP[n.getVariantIndex()] = targetP;
    n.invalidateValidationLevel();
    return *this;
}

double AcDcConverter::getTargetP() const {
    return m_targetP.at(getNetwork().getVariantIndex());
}

AcDcConverter& AcDcConverter::setTargetVdc(double targetVdc) {
    Network& n = getNetwork();
    checkAcDcConverterControl(*this, getControlMode(), getTargetP(), targetVdc, n.getMinimumValidationLevel());
    m_targetVdc[n.getVariantIndex()] = targetVdc;
    n.invalidateValidationLevel();
    return *this;
}

double AcDcConverter::getMinP() const{
    return m_minP;
}
AcDcConverter& AcDcConverter::setMinP(double minP) {
    checkMinP(*this, minP);
    checkActivePowerLimits(*this, minP, m_maxP);
    m_minP = minP;

    return *this;
}
double AcDcConverter::getMaxP() const {
    return m_maxP;
}
AcDcConverter& AcDcConverter::setMaxP(double maxP) {
    checkMaxP(*this, maxP);
    checkActivePowerLimits(*this, m_minP, maxP);
    m_maxP = maxP;

    return *this;
}

double AcDcConverter::getTargetVdc() const {
    return m_targetVdc.at(getNetwork().getVariantIndex());
}


void AcDcConverter::remove() {
    DcTopologyModel& dcTopology = getParentNetwork().getDcTopologyModel();
    for (unsigned long dcterminalIndex = 0 ; dcterminalIndex < getDcTerminalsCount(); dcterminalIndex++) {
        DcTerminal& dcTerminal = DcConnectable::getDcTerminal(dcterminalIndex);
        dcTopology.detach(dcTerminal);
    }

    if(static_cast<bool>(m_pccRegulatingTerminal)){
        m_pccRegulatingTerminal.get().unregisterReferrer(*this);
    }

    //no use of ReferrerManager<DcTerminal> so we do not have to worry about dcTerminals owned by DcConnectable :
    Connectable::remove();
}

void AcDcConverter::unsetSolvedValues() {
    Connectable::unsetSolvedValues();
    DcConnectable::unsetSolvedValues();
}


DroopCurveAdder AcDcConverter::newDroopCurve() {
    return DroopCurveAdder(*this);
}

stdcxx::CReference<DroopCurve> AcDcConverter::getDroopCurve() const {
    return stdcxx::cref(m_droopCurve);
}

AcDcConverter& AcDcConverter::removeDroopCurve() {
    m_droopCurve.reset();
    return *this;
}

DroopCurve& AcDcConverter::setDroopCurve(std::unique_ptr<DroopCurve>&& curve) {
    if(static_cast<bool>(m_droopCurve)) {
        m_droopCurve.reset();
    }
    m_droopCurve = std::move(curve);
    return *m_droopCurve;
}

namespace Enum {

template <>
const std::initializer_list<std::string>& getNames<AcDcConverter::ControlMode>() {
    static std::initializer_list<std::string> s_acdcConverterControlModeNames {
        "P_PCC",
        "V_DC",
        "P_PCC_DROOP"
    };
    return s_acdcConverterControlModeNames;
}

}  // namespace Enum

}  // namespace iidm

}  // namespace powsybl
