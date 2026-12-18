/**
 * Copyright (c) 2019, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_CONVERTER_CONSTANTS_HPP
#define POWSYBL_IIDM_CONVERTER_CONSTANTS_HPP

#include <string>

#include <powsybl/stdcxx/optional.hpp>

namespace powsybl {

namespace iidm {

namespace converter {

static const char* const AC = "ac";
static const char* const ACCEPTABLE_DURATION = "acceptableDuration";
static const char* const ACTIVE_POWER_LIMITS = "activePowerLimits";
static const char* const ACTIVE_POWER_LIMITS_1 = "activePowerLimits1";
static const char* const ACTIVE_POWER_LIMITS_2 = "activePowerLimits2";
static const char* const ACTIVE_POWER_LIMITS_3 = "activePowerLimits3";
static const char* const ACTIVE_POWER_SETPOINT = "activePowerSetpoint";
static const char* const ALIAS = "alias";
static const char* const ALPHA = "alpha";
static const char* const ANGLE = "angle";
static const char* const APPARENT_POWER_LIMITS = "apparentPowerLimits";
static const char* const APPARENT_POWER_LIMITS_1 = "apparentPowerLimits1";
static const char* const APPARENT_POWER_LIMITS_2 = "apparentPowerLimits2";
static const char* const APPARENT_POWER_LIMITS_3 = "apparentPowerLimits3";
static const char* const AREA = "area";
static const char* const AREA_TYPE = "areaType";
static const char* const AREA_BOUNDARY = "areaBoundary";
static const char* const B = "b";
static const char* const B_MIN = "bMin";
static const char* const B_MAX = "bMax";
static const char* const B_PER_SECTION = "bPerSection";
static const char* const B1 = "b1";
static const char* const B1_ = "b1_";
static const char* const B2 = "b2";
static const char* const B2_ = "b2_";
static const char* const B3 = "b3";
static const char* const BATTERY = "battery";
static const char* const BOUNDARY_LINE = "boundaryLine";
static const char* const BOUNDARY_LINE_ID1 = "boundaryLineId1";
static const char* const BOUNDARY_LINE_ID2 = "boundaryLineId2";
static const char* const BOUNDARY_REF = "boundaryRef";
static const char* const BRANCH_ID = "branchId";
static const char* const BRANCH_TRIPPING = "branchTripping";
static const char* const BUS = "bus";
static const char* const BUS1 = "bus1";
static const char* const BUS2 = "bus2";
static const char* const BUS_BREAKER_TOPOLOGY = "busBreakerTopology";
static const char* const BUSBAR_SECTION = "busbarSection";
static const char* const C0P = "c0p";
static const char* const C1P = "c1p";
static const char* const C2P = "c2p";
static const char* const C0Q = "c0q";
static const char* const C1Q = "c1q";
static const char* const C2Q = "c2q";
static const char* const CASE_DATE = "caseDate";
static const char* const CONNECTABLE_BUS = "connectableBus";
static const char* const CONNECTABLE_BUS1 = "connectableBus1";
static const char* const CONNECTABLE_BUS2 = "connectableBus2";
static const char* const CONNECTED = "connected";
static const char* const CONTROL_MODE = "controlMode";
static const char* const CONVERTER_STATION1 = "converterStation1";
static const char* const CONVERTER_STATION2 = "converterStation2";
static const char* const CONVERTERS_MODE = "convertersMode";
static const char* const COUNTRY = "country";
static const char* const CURRENT_LIMIT = "currentLimit";
static const char* const CURRENT_LIMITS = "currentLimits";
static const char* const CURRENT_LIMITS1 = "currentLimits1";
static const char* const CURRENT_LIMITS2 = "currentLimits2";
static const char* const CURRENT_LIMITS3 = "currentLimits3";
static const char* const CURRENT_SECTION_COUNT = "currentSectionCount";
static const char* const DANGLING_LINE = "danglingLine";
static const char* const DANGLING_LINE_ID1 = "danglingLineId1";
static const char* const DANGLING_LINE_ID2 = "danglingLineId2";
static const char* const DC_CONNECTED = "dcConnected";
static const char* const DC_GROUND = "dcGround";
static const char* const DC_I = "dcI";
static const char* const DC_LINE = "dcLine";
static const char* const DC_NODE = "dcNode";
static const char* const DC_P = "dcP";
static const char* const DC_SWITCH = "dcSwitch";
static const char* const DROOP_CURVE = "droopCurve";
static const char* const ENABLED = "enabled";
static const char* const ENERGY_SOURCE = "energySource";
static const char* const EQUIVALENT_LOCAL_TARGET_V = "equivalentLocalTargetV";
static const char* const EXPONENTIAL_MODEL = "exponentialModel";
static const char* const EXTENSION = "extension";
static const char* const FICTITIOUS = "fictitious";
static const char* const FICTITIOUS_ = "fictitious_";
static const char* const FICTITIOUS_INJECTION = "inj";
static const char* const FICTITIOUS_P0 = "fictitiousP0";
static const char* const FICTITIOUS_Q0 = "fictitiousQ0";
static const char* const FIXED_TAP_REGULATION_MODE = "FIXED_TAP";
static const char* const FORECAST_DISTANCE = "forecastDistance";
static const char* const FROM = "from";
static const char* const G = "g";
static const char* const G_PER_SECTION = "gPerSection";
static const char* const G1 = "g1";
static const char* const G1_ = "g1_";
static const char* const G2 = "g2";
static const char* const G2_ = "g2_";
static const char* const G3 = "g3";
static const char* const GENERATION = "generation";
static const char* const GENERATION_MAX_P = "generationMaxP";
static const char* const GENERATION_MIN_P = "generationMinP";
static const char* const GENERATION_TARGET_P = "generationTargetP";
static const char* const GENERATION_TARGET_Q = "generationTargetQ";
static const char* const GENERATION_TARGET_V = "generationTargetV";
static const char* const GENERATION_VOLTAGE_REGULATION_ON = "generationVoltageRegulationOn";
static const char* const GENERATOR = "generator";
static const char* const GEOGRAPHICAL_TAGS = "geographicalTags";
static const char* const GROUND = "ground";
static const char* const HIGH_LIMIT = "highLimit";
static const char* const HIGH_VOLTAGE_LIMIT = "highVoltageLimit";
static const char* const HVDC_LINE = "hvdcLine";
static const char* const ID = "id";
static const char* const ID_ = "id_";
static const char* const IDLE_LOSS = "idleLoss";
static const char* const INTERCHANGE_TARGET = "interchangeTarget";
static const char* const IS_CONDENSER = "isCondenser";
static const char* const INTERNAL_CONNECTION = "internalConnection";
static const char* const K = "k";
static const char* const KEY = "key";
static const char* const KIND = "kind";
static const char* const LINE_COMMUTATED_CONVERTER = "lineCommutatedConverter";
static const char* const LCC_CONVERTER_STATION = "lccConverterStation";
static const char* const LIMITS_GROUP = "operationalLimitsGroup";
static const char* const LIMITS_GROUP_1 = "operationalLimitsGroup1";
static const char* const LIMITS_GROUP_2 = "operationalLimitsGroup2";
static const char* const LIMITS_GROUP_3 = "operationalLimitsGroup3";
static const char* const LINE = "line";
static const char* const LOAD = "load";
static const char* const LOAD_TAP_CHANGING_CAPABILITIES = "loadTapChangingCapabilities";
static const char* const LOAD_TYPE = "loadType";
static const char* const LOSS_FACTOR = "lossFactor";
static const char* const LOW_LIMIT = "lowLimit";
static const char* const LOW_TAP_POSITION = "lowTapPosition";
static const char* const LOW_VOLTAGE_LIMIT = "lowVoltageLimit";
static const char* const MAX_P = "maxP";
static const char* const MAX_Q = "maxQ";
static const char* const MAX_V = "maxV";
static const char* const MAXIMUM_SECTION_COUNT = "maximumSectionCount";
static const char* const MIN_MAX_REACTIVE_LIMITS = "minMaxReactiveLimits";
static const char* const MIN_P = "minP";
static const char* const MIN_Q = "minQ";
static const char* const MIN_V = "minV";
static const char* const MINIMUM_VALIDATION_LEVEL = "minimumValidationLevel";
static const char* const MONITORED_ELEMENT_ID = "monitoredElementId";
static const char* const NAME = "name";
static const char* const NAME_ = "name_";
static const char* const NETWORK = "network";
static const char* const NODE = "node";
static const char* const NODE_BREAKER_TOPOLOGY = "nodeBreakerTopology";
static const char* const NODE_COUNT = "nodeCount";
static const char* const NODE1 = "node1";
static const char* const NODE2 = "node2";
static const char* const NODES = "nodes";
static const char* const NOMINAL_V = "nominalV";
static const char* const NP = "np";
static const char* const NQ = "nq";
static const char* const NUMBER = "number";
static const char* const OPEN = "open";
static const char* const OPEN_ACTION = "openAction";
static const char* const OVERLOAD_MANAGEMENT_SYSTEM = "overloadManagementSystem";
static const char* const P = "p";
static const char* const P0 = "p0";
static const char* const PAIRING_KEY = "pairingKey";
static const char* const PCC_TERMINAL = "pccTerminal";
static const char* const PERMANENT_LIMIT = "permanentLimit";
static const char* const PERMANENT_LIMIT_NAME = "permanentLimitName";
static const char* const PHASE_TAP_CHANGER = "phaseTapChanger";
static const char* const PHASE_TAP_CHANGER1 = "phaseTapChanger1";
static const char* const PHASE_TAP_CHANGER2 = "phaseTapChanger2";
static const char* const PHASE_TAP_CHANGER3 = "phaseTapChanger3";
static const char* const POINT = "point";
static const char* const POWER_FACTOR = "powerFactor";
static const char* const PROPERTY = "property";
static const char* const Q = "q";
static const char* const Q0 = "q0";
static const char* const R = "r";
static const char* const R_ = "r_";
static const char* const R1 = "r1";
static const char* const R2 = "r2";
static const char* const R3 = "r3";
static const char* const RATED_S = "ratedS";
static const char* const RATED_S1 = "ratedS1";
static const char* const RATED_S2 = "ratedS2";
static const char* const RATED_S3 = "ratedS3";
static const char* const RATED_U0 = "ratedU0";
static const char* const RATED_U1 = "ratedU1";
static const char* const RATED_U2 = "ratedU2";
static const char* const RATED_U3 = "ratedU3";
static const char* const RATIO_TAP_CHANGER = "ratioTapChanger";
static const char* const RATIO_TAP_CHANGER1 = "ratioTapChanger1";
static const char* const RATIO_TAP_CHANGER2 = "ratioTapChanger2";
static const char* const RATIO_TAP_CHANGER3 = "ratioTapChanger3";
static const char* const REACTIVE_CAPABILITY_CURVE = "reactiveCapabilityCurve";
static const char* const REACTIVE_MODEL = "reactiveModel";
static const char* const REACTIVE_POWER_SET_POINT = "reactivePowerSetPoint";
static const char* const REACTIVE_POWER_SETPOINT = "reactivePowerSetpoint";
static const char* const REGULATING = "regulating";
static const char* const REGULATION_MODE = "regulationMode";
static const char* const REGULATING_TERMINAL = "regulatingTerminal";
static const char* const REGULATION_VALUE = "regulationValue";
static const char* const RESISTIVE_LOSS = "resistiveLoss";
static const char* const RETAINED = "retained";
static const char* const RHO = "rho";
static const char* const SECTION = "section";
static const char* const SECTION_COUNT = "sectionCount";
static const char* const SEGMENT = "segment";
static const char* const SELECTED_GROUP_ID = "selectedOperationalLimitsGroupId";
static const char* const SELECTED_GROUP_IDS = "selectedOperationalLimitsGroupIds";
static const char* const SHUNT = "shunt";
static const char* const SHUNT_COMPENSATOR = "shuntCompensator";
static const char* const SHUNT_LINEAR_MODEL = "shuntLinearModel";
static const char* const SHUNT_NON_LINEAR_MODEL = "shuntNonLinearModel";
static const char* const SIDE = "side";
static const char* const SOLVED_SECTION_COUNT = "solvedSectionCount";
static const char* const SOLVED_TAP_POSITION = "solvedTapPosition";
static const char* const SOURCE_FORMAT = "sourceFormat";
static const char* const STATIC_VAR_COMPENSATOR = "staticVarCompensator";
static const char* const STEADY_STATE_HYPOTHESIS = "STEADY_STATE_HYPOTHESIS";
static const char* const STEP = "step";
static const char* const SUBSTATION = "substation";
static const char* const SWITCH = "switch";
static const char* const SWITCH_ID = "switchId";
static const char* const SWITCH_TRIPPING = "switchTripping";
static const char* const SWITCHING_LOSS = "switchingLoss";
static const char* const TAP_POSITION = "tapPosition";
static const char* const TARGET_DEADBAND = "targetDeadband";
static const char* const TARGET_P = "targetP";
static const char* const TARGET_Q = "targetQ";
static const char* const TARGET_V = "targetV";
static const char* const TARGET_VDC = "targetVdc";
static const char* const TEMPORARY_LIMIT = "temporaryLimit";
static const char* const TERMINAL_REF = "terminalRef";
static const char* const THREE_WINDINGS_TRANSFORMER = "threeWindingsTransformer";
static const char* const THREE_WINDINGS_TRANSFORMER_ID = "threeWindingsTransformerId";
static const char* const THREE_WINDINGS_TRANSFORMER_TRIPPING = "threeWindingsTransformerTripping";
static const char* const TIE_LINE = "tieLine";
static const char* const TO = "to";
static const char* const TOPOLOGY_KIND = "topologyKind";
static const char* const TSO = "tso";
static const char* const TWO_WINDINGS_TRANSFORMER = "twoWindingsTransformer";
static const char* const TYPE = "type";
static const char* const UCTE_XNODE_CODE = "ucteXnodeCode";
static const char* const V = "v";
static const char* const VALUE = "value";
static const char* const VOLTAGE_ANGLE_LIMIT = "voltageAngleLimit";
static const char* const VOLTAGE_LEVEL = "voltageLevel";
static const char* const VOLTAGE_LEVEL_ID = "voltageLevelId";
static const char* const VOLTAGE_LEVEL_ID1 = "voltageLevelId1";
static const char* const VOLTAGE_LEVEL_ID2 = "voltageLevelId2";
static const char* const VOLTAGE_LEVEL_REF = "voltageLevelRef";
static const char* const VOLTAGE_REGULATOR_ON = "voltageRegulatorOn";
static const char* const VOLTAGE_SET_POINT = "voltageSetPoint";
static const char* const VOLTAGE_SETPOINT = "voltageSetpoint";
static const char* const VOLTAGE_SOURCE_CONVERTER = "voltageSourceConverter";
static const char* const VSC_CONVERTER_STATION = "vscConverterStation";
static const char* const X = "x";
static const char* const X_ = "x_";
static const char* const X1 = "x1";
static const char* const X2 = "x2";
static const char* const X3 = "x3";
static const char* const XNODE_P_ = "xnodeP_";
static const char* const XNODE_Q_ = "xnodeQ_";
static const char* const ZIP_MODEL = "zipModel";

std::string toString(const char* attribute, stdcxx::optional<int> index);

}  // namespace converter

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_CONVERTER_CONSTANTS_HPP

