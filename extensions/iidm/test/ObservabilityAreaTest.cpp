/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <boost/test/unit_test.hpp>

#include <powsybl/iidm/LineAdder.hpp>
#include <powsybl/iidm/Load.hpp>
#include <powsybl/iidm/LoadAdder.hpp>
#include <powsybl/iidm/Network.hpp>
#include <powsybl/iidm/VoltageLevel.hpp>

#include <powsybl/iidm/extensions/iidm/BusBreakerObservabilityArea.hpp>
#include <powsybl/iidm/extensions/iidm/NodeBreakerObservabilityArea.hpp>
#include <powsybl/iidm/extensions/iidm/ObservabilityArea.hpp>
#include <powsybl/iidm/extensions/iidm/ObservabilityAreaAdder.hpp>

#include <powsybl/iidm/util/Networks.hpp>

#include <powsybl/network/EurostagFactory.hpp>
#include <powsybl/network/FictitiousSwitchFactory.hpp>

#include <powsybl/stdcxx/math.hpp>

#include <powsybl/test/AssertionUtils.hpp>
#include <powsybl/test/ResourceFixture.hpp>
#include <powsybl/test/converter/RoundTrip.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

BOOST_AUTO_TEST_SUITE(ObservabilityAreaTestSuite)

Network createBusBreakerNetwork() {
    Network network = ::powsybl::network::EurostagFactory::createTutorial1Network();
    VoltageLevel& vlgen = network.getVoltageLevel("VLGEN");
    vlgen.getBusBreakerView().newBus().setId("TEST").add();
    vlgen.getBusBreakerView().newBus().setId("TEST2").add();
    vlgen.getBusBreakerView().newSwitch().setId("TEST_SW").setBus1("NGEN").setBus2("TEST").setOpen(false).add();
    vlgen.getBusBreakerView().newSwitch().setId("TEST2_SW").setBus1("TEST").setBus2("TEST2").setOpen(true).add();
    network.newLine().setId("TEST_L").setVoltageLevel1(vlgen.getId()).setBus1("TEST2").setVoltageLevel2("VLHV1").setBus2("NHV1")
                .setR(3).setX(33).setG1(0.0).setB1(0.0).setG2(0.0).setB2(0.0).add();
    return network;
}

Network createNodeBreakerNetwork() {
    Network network = ::powsybl::network::FictitiousSwitchFactory::create();
    VoltageLevel& vlC = network.getVoltageLevel("C");
    vlC.getNodeBreakerView().newBusbarSection().setId("TEST_BBS").setNode(9).add();
    vlC.getNodeBreakerView().newSwitch().setId("TEST_SW").setNode1(9).setNode2(10).setOpen(true).setKind(SwitchKind::DISCONNECTOR).add();

    network.newLine().setId("TEST_L").setVoltageLevel1(vlC.getId()).setNode1(10).setVoltageLevel2("N").setNode2(30)
        .setR(3).setX(33).setG1(0.0).setB1(0.0).setG2(0.0).setB2(0.0).add();

    return network;
}

ObservabilityArea::ObservabilityStatus getStatus(unsigned long n) {
        if (n % 2 == 0) {
            return ObservabilityArea::ObservabilityStatus::NON_OBSERVABLE;
        } else if (n % 3 == 0) {
            return ObservabilityArea::ObservabilityStatus::OBSERVABLE;
        } else {
            return ObservabilityArea::ObservabilityStatus::BORDER;
        }
}

void populateBusBreakerAreaFromBusView(VoltageLevel& voltageLevel) {
    ObservabilityAreaAdder adder = voltageLevel.newExtension<ObservabilityAreaAdder>();
    unsigned long n = 1;
    for (const auto& bus : voltageLevel.getBusView().getBuses()) {
        adder.withObservabilityAreaByBusViewBus(bus.getId(), n, getStatus(n));
        n++;
    }
    adder.add();
}

void populateNodeBreakerAreaFromNodes(VoltageLevel& voltageLevel) {
    ObservabilityAreaAdder adder = voltageLevel.newExtension<ObservabilityAreaAdder>();
    auto nodesByBus = Networks::getNodesByBus(voltageLevel);
    unsigned long n = 1;
    for (const auto& bus : voltageLevel.getBusView().getBuses()) {
        adder.withObservabilityAreaByNodes(nodesByBus.at(bus.getId()), n, getStatus(n));
        n++;
    }
    adder.add();
}


BOOST_AUTO_TEST_CASE(shouldCreateNodeBreakerImplementationFromBusViewAndNodes) {
    Network network = createNodeBreakerNetwork();
    VoltageLevel& vlC = network.getVoltageLevel("C");
    VoltageLevel& vlN = network.getVoltageLevel("N");

    vlC.newExtension<ObservabilityAreaAdder>()
        .withObservabilityAreaByBusViewBus("C_0", 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
        .add();

    POWSYBL_ASSERT_REF_TRUE(vlC.findExtension<ObservabilityArea>());
    auto& extensionFromBusView = vlC.getExtension<ObservabilityArea>();
    
    //Though Only 'ObservabilityArea' extension type exists:
    POWSYBL_ASSERT_REF_FALSE(vlC.findExtension<NodeBreakerObservabilityArea>());
    //It is a NodeBreakerObservabilityArea :
    BOOST_CHECK(stdcxx::isInstanceOf<NodeBreakerObservabilityArea>(extensionFromBusView));

    vlN.newExtension<ObservabilityAreaAdder>()
        .withObservabilityAreaByNodes({0}, 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
        .add();

    POWSYBL_ASSERT_REF_TRUE(vlN.findExtension<ObservabilityArea>());
    auto& extensionFromNodeView = vlN.getExtension<ObservabilityArea>();
    
    //Though Only 'ObservabilityArea' extension type exists:
    POWSYBL_ASSERT_REF_FALSE(vlN.findExtension<NodeBreakerObservabilityArea>());
    //It is a NodeBreakerObservabilityArea :
    BOOST_CHECK(stdcxx::isInstanceOf<NodeBreakerObservabilityArea>(extensionFromNodeView));

}

BOOST_AUTO_TEST_CASE(shouldCreateBusBreakerImplementationFromBusViewAndBusBreakerBuses) {
    Network network = createBusBreakerNetwork();
    VoltageLevel& vl = network.getVoltageLevel("VLGEN");

    vl.newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByBusViewBus("VLGEN_0", 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .add();
    POWSYBL_ASSERT_REF_TRUE(vl.findExtension<ObservabilityArea>());
    auto& fromBusView = vl.getExtension<ObservabilityArea>();

    //Though Only 'ObservabilityArea' extension type exists:
    POWSYBL_ASSERT_REF_FALSE(vl.findExtension<BusBreakerObservabilityArea>());
    //It is a BusBreakerObservabilityArea :
    BOOST_CHECK(stdcxx::isInstanceOf<BusBreakerObservabilityArea>(fromBusView));

    vl.newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByBusBreakerViewBuses({"NGEN"}, 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .add();
    POWSYBL_ASSERT_REF_TRUE(vl.findExtension<ObservabilityArea>());
    auto& fromBusBreakerView = vl.getExtension<ObservabilityArea>();

    POWSYBL_ASSERT_REF_FALSE(vl.findExtension<BusBreakerObservabilityArea>());
    BOOST_CHECK(stdcxx::isInstanceOf<BusBreakerObservabilityArea>(fromBusBreakerView));
}

BOOST_AUTO_TEST_CASE(shouldRejectUnsupportedTopologyInputs) {
    Network nodeBreakerNetwork = createNodeBreakerNetwork();

    auto observabilityAreaAdder = nodeBreakerNetwork.getVoltageLevel("C").newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByBusBreakerViewBuses({"C"}, 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE);
    POWSYBL_ASSERT_THROW(observabilityAreaAdder.add(), PowsyblException, "Observability areas must be exclusively filled by bus-view buses or nodes in node-breaker voltage levels");

    Network busBreakerNetwork = createBusBreakerNetwork();
    auto observabilityAreaAdder1 = busBreakerNetwork.getVoltageLevel("VLGEN").newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByNodes({1}, 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE);
    POWSYBL_ASSERT_THROW(observabilityAreaAdder1.add(), PowsyblException, "Observability areas must be exclusively filled by bus-view buses or bus-breaker-view buses in bus-breaker voltage levels");
    
}

BOOST_AUTO_TEST_CASE(shouldRejectMixedPopulationStrategies) {
    Network nodeBreakerNetwork = createNodeBreakerNetwork();
    auto observabilityAreaAdder = nodeBreakerNetwork.getVoltageLevel("C")
                .newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByBusViewBus("C_0", 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .withObservabilityAreaByNodes({0}, 2, ObservabilityArea::ObservabilityStatus::BORDER);
    POWSYBL_ASSERT_THROW(observabilityAreaAdder.add(), PowsyblException, "Observability areas must be exclusively filled by bus-view buses OR nodes, not both");

    Network busBreakerNetwork = createBusBreakerNetwork();
    auto observabilityAreaAdder1 = busBreakerNetwork.getVoltageLevel("VLGEN")
                .newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByBusViewBus("VLGEN_0", 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .withObservabilityAreaByBusBreakerViewBuses({"NGEN"}, 2, ObservabilityArea::ObservabilityStatus::BORDER);
    POWSYBL_ASSERT_THROW(observabilityAreaAdder1.add(), PowsyblException, "Observability areas must be exclusively filled by bus-view buses OR nodes, not both");
}

BOOST_AUTO_TEST_CASE(shouldPreserveCurrentOverwriteBehavior) {
    Network busBreakerNetwork = createBusBreakerNetwork();
    busBreakerNetwork.getVoltageLevel("VLGEN").newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByBusViewBus("VLGEN_0", 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .withObservabilityAreaByBusViewBus("VLGEN_0", 2, ObservabilityArea::ObservabilityStatus::BORDER)
                .add();
    auto& busBreakerArea = busBreakerNetwork.getVoltageLevel("VLGEN").getExtension<ObservabilityArea>();
    POWSYBL_ASSERT_REF_TRUE(busBreakerArea.getBusView().getObservabilityArea("VLGEN_0"));
    BOOST_CHECK_EQUAL(2, busBreakerArea.getBusView().getObservabilityArea("VLGEN_0").get().getAreaNumber());
    BOOST_CHECK_EQUAL(ObservabilityArea::ObservabilityStatus::BORDER, busBreakerArea.getBusView().getObservabilityArea("VLGEN_0").get().getStatus());

    Network nodeBreakerNetwork = createNodeBreakerNetwork();
    nodeBreakerNetwork.getVoltageLevel("C").newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByNodes({0}, 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .withObservabilityAreaByNodes({0}, 2, ObservabilityArea::ObservabilityStatus::NON_OBSERVABLE)
                .add();
    auto& nodeBreakerArea = nodeBreakerNetwork.getVoltageLevel("C").getExtension<ObservabilityArea>();
    POWSYBL_ASSERT_REF_TRUE(nodeBreakerArea.getNodeBreakerView().getObservabilityArea(0));
    BOOST_CHECK_EQUAL(2, nodeBreakerArea.getNodeBreakerView().getObservabilityArea(0).get().getAreaNumber());
    BOOST_CHECK_EQUAL(ObservabilityArea::ObservabilityStatus::NON_OBSERVABLE, nodeBreakerArea.getNodeBreakerView().getObservabilityArea(0).get().getStatus());
}

BOOST_AUTO_TEST_CASE(shouldAllowEmptyExtensionCreation) {
    Network nodeBreakerNetwork = createNodeBreakerNetwork();
    nodeBreakerNetwork.getVoltageLevel("C").newExtension<ObservabilityAreaAdder>().add();
    POWSYBL_ASSERT_REF_TRUE(nodeBreakerNetwork.getVoltageLevel("C").findExtension<ObservabilityArea>());
    auto& nodeBreakerArea = nodeBreakerNetwork.getVoltageLevel("C").getExtension<ObservabilityArea>();
    BOOST_CHECK(nodeBreakerArea.getObservabilityAreas().empty());
    BOOST_CHECK(!nodeBreakerArea.isConsistentWithTopology());

    Network busBreakerNetwork = createBusBreakerNetwork();
    busBreakerNetwork.getVoltageLevel("VLGEN").newExtension<ObservabilityAreaAdder>().add();
    POWSYBL_ASSERT_REF_TRUE(busBreakerNetwork.getVoltageLevel("VLGEN").findExtension<ObservabilityArea>());
    auto& busBreakerArea = busBreakerNetwork.getVoltageLevel("VLGEN").getExtension<ObservabilityArea>();
    BOOST_CHECK(busBreakerArea.getObservabilityAreas().empty());
    BOOST_CHECK(!busBreakerArea.isConsistentWithTopology());
}

BOOST_AUTO_TEST_CASE(NBKshouldExposeAreasFromNodeDefinition) {
    Network network = createNodeBreakerNetwork();
    VoltageLevel& vlC = network.getVoltageLevel("C");
    populateNodeBreakerAreaFromNodes(vlC);
    auto& ext = vlC.getExtension<ObservabilityArea>();
    auto nodesByBus = Networks::getNodesByBus(vlC);

    unsigned long n = 1;
    for (const auto& bus : vlC.getBusView().getBuses()) {
        auto area = ext.getBusView().getObservabilityArea(bus.getId());
        POWSYBL_ASSERT_REF_TRUE(area);
        BOOST_CHECK_EQUAL(n, area.get().getAreaNumber());
        BOOST_CHECK_EQUAL(getStatus(n), area.get().getStatus());
        
        auto areaTerminals = area.get().getTerminals();
        //Check that each terminal of the bus is present in the area Terminals :
        for (const auto& terminal : bus.getConnectedTerminals()) {
            POWSYBL_ASSERT_REF_TRUE(ext.getObservabilityArea(terminal));
            BOOST_CHECK_EQUAL(n, ext.getObservabilityArea(terminal).get().getAreaNumber());

            auto it = std::find_if(areaTerminals.begin(), areaTerminals.end(), [&terminal](const stdcxx::CReference<Terminal>& terminalRef) {
                return (static_cast<bool>(terminalRef) && stdcxx::areSame(terminal, terminalRef.get()));
            });
            BOOST_CHECK(it!=areaTerminals.end());
        }

        for (const auto& busBreakerBusId : vlC.getBusBreakerView().getBusesIdsFromBusViewBusId(bus.getId())) {
            auto busBreakerArea = ext.getBusBreakerView().getObservabilityArea(busBreakerBusId);
            POWSYBL_ASSERT_REF_TRUE(busBreakerArea);
            BOOST_CHECK_EQUAL(n, busBreakerArea.get().getAreaNumber());
        }

        for (const auto& node : nodesByBus.at(bus.getId())) {
            auto nodeBreakerArea = ext.getNodeBreakerView().getObservabilityArea(node);
            POWSYBL_ASSERT_REF_TRUE(nodeBreakerArea);
            BOOST_CHECK_EQUAL(n, nodeBreakerArea.get().getAreaNumber());
        }

        n++;
    }

    BOOST_CHECK_EQUAL(boost::size(vlC.getBusView().getBuses()), ext.getObservabilityAreas().size());
    BOOST_CHECK(ext.isConsistentWithTopology());
}

BOOST_AUTO_TEST_CASE(NBKshouldExposeNodeMapsAndTopologySpecificData) {
    Network network = createNodeBreakerNetwork();
    VoltageLevel& vlC = network.getVoltageLevel("C");
    populateNodeBreakerAreaFromNodes(vlC);
    auto& ext = vlC.getExtension<ObservabilityArea>();

    auto nodeAreas = ext.getNodeBreakerView().getObservabilityAreaByNode();

    std::set<unsigned long> nodeAreasNodes;
    std::set<unsigned long> expectedNodeAreasNodes = {0, 1, 2, 3, 4};
    for (const auto& nodeArea : nodeAreas) {
        nodeAreasNodes.emplace(nodeArea.first);
    }
    BOOST_CHECK_EQUAL_COLLECTIONS(expectedNodeAreasNodes.begin(), expectedNodeAreasNodes.end(), nodeAreasNodes.begin(), nodeAreasNodes.end());

    auto& nodeArea = nodeAreas.at(0);
    //nodeAreas map is local and modifying it, won't modify the extension
    nodeAreas[99] = stdcxx::cref(nodeArea.get());
    nodeAreas = ext.getNodeBreakerView().getObservabilityAreaByNode();
    BOOST_CHECK(!nodeAreas.count(99));

    //same for the nodes set of an area:
    auto nodes = nodeArea.get().getNodeBreakerData().getNodes();
    nodes.emplace(99);
    nodes = nodeArea.get().getNodeBreakerData().getNodes();
    BOOST_CHECK_EQUAL_COLLECTIONS(expectedNodeAreasNodes.begin(), expectedNodeAreasNodes.end(), nodes.begin(), nodes.end());

    const auto& busBreakerData = nodeArea.get().getBusBreakerData();
    POWSYBL_ASSERT_THROW(busBreakerData.getBusIds(), PowsyblException, "Not supported in a node breaker topology");

    for (const auto& pair : ext.getBusBreakerView().getObservabilityAreaByBus()) {
        POWSYBL_ASSERT_REF_TRUE(pair.second);
    }
    POWSYBL_ASSERT_REF_FALSE(ext.getBusBreakerView().getObservabilityArea("", false));

}

BOOST_AUTO_TEST_CASE(NBKshouldExposeAreasFromBusViewDefinition) {
    Network network = createNodeBreakerNetwork();
    VoltageLevel& vlC = network.getVoltageLevel("C");
    auto adder = vlC.newExtension<ObservabilityAreaAdder>();
    unsigned long n = 1;
    for (const auto& bus : vlC.getBusView().getBuses()) {
        adder.withObservabilityAreaByBusViewBus(bus.getId(), 10 * n, getStatus(n));
        n++;
    }
    adder.add();

    auto& ext = vlC.getExtension<ObservabilityArea>();
    n = 1;
    for (const auto& bus : vlC.getBusView().getBuses()) {
        POWSYBL_ASSERT_REF_TRUE(ext.getBusView().getObservabilityArea(bus.getId()));
        BOOST_CHECK_EQUAL(10*n, ext.getBusView().getObservabilityArea(bus.getId()).get().getAreaNumber());
        BOOST_CHECK_EQUAL(getStatus(n), ext.getBusView().getObservabilityArea(bus.getId()).get().getStatus());
        n++;
    }

    BOOST_CHECK(ext.isConsistentWithTopology());
}

BOOST_AUTO_TEST_CASE(NBKshouldReturnNullForNewBusAfterTopologyChange) {
    Network network = createNodeBreakerNetwork();
    VoltageLevel& vlC = network.getVoltageLevel("C");
    populateNodeBreakerAreaFromNodes(vlC);
    auto& ext = vlC.getExtension<ObservabilityArea>();

    vlC.getNodeBreakerView().getSwitch("TEST_SW").get().setOpen(false);

    POWSYBL_ASSERT_REF_TRUE(vlC.getBusView().getBus("C_9"));
    POWSYBL_ASSERT_REF_FALSE(ext.getBusView().getObservabilityArea("C_9"));
    POWSYBL_ASSERT_REF_FALSE(ext.getBusView().getObservabilityAreaByBus(false).at("C_9"));

    POWSYBL_ASSERT_REF_FALSE(vlC.getBusBreakerView().getBus("TEST_BBS"));
    BOOST_CHECK(!ext.getBusBreakerView().getObservabilityAreaByBus(false).count("TEST_BBS"));

    BOOST_CHECK(!ext.isConsistentWithTopology());
}

BOOST_AUTO_TEST_CASE(NBKshouldHandlePartiallyDefinedAndConflictingCurrentBuses) {
    Network network = createNodeBreakerNetwork();
    VoltageLevel& vlC = network.getVoltageLevel("C");
    populateNodeBreakerAreaFromNodes(vlC);
    auto& ext = vlC.getExtension<ObservabilityArea>();

    //Modify topology by adding closed switch:
    vlC.getNodeBreakerView().newSwitch().setId("TEST2_SW").setNode1(0).setNode2(9).setOpen(false).setKind(SwitchKind::DISCONNECTOR).add();
    vlC.getTopologyModel().invalidateCache(); // Switch add() does not invalidate cache in cpp implementation
    const auto& extBusView = ext.getBusView();

    POWSYBL_ASSERT_THROW(extBusView.getObservabilityArea("C_0"), PowsyblException, "Inconsistent observability areas: only part of nodes of bus-view bus C_0 are defined");

    const auto& survivingArea = extBusView.getObservabilityArea("C_0", false);
    POWSYBL_ASSERT_REF_TRUE(survivingArea);
    BOOST_CHECK_EQUAL(1, survivingArea.get().getAreaNumber());
    BOOST_CHECK_EQUAL(1, extBusView.getObservabilityAreaByBus(false).at("C_0").get().getAreaNumber());
    
    for (const auto& pair : ext.getBusBreakerView().getObservabilityAreaByBus(false)) {
        if(pair.second) {
            BOOST_CHECK_EQUAL(1, pair.second.get().getAreaNumber());
        }
    }

    Network conflictingNetwork = createNodeBreakerNetwork();
    VoltageLevel& conflictingVl = conflictingNetwork.getVoltageLevel("C");
    conflictingVl.newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByNodes({0, 1}, 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .withObservabilityAreaByNodes({2, 3, 4}, 2, ObservabilityArea::ObservabilityStatus::BORDER)
                .add();
    auto& conflictingArea = conflictingVl.getExtension<ObservabilityArea>();

    const auto& conflictingBusView = conflictingArea.getBusView();
    POWSYBL_ASSERT_THROW(conflictingBusView.getObservabilityArea("C_0"), PowsyblException, "Inconsistent observability areas: bus-view bus C_0 has different area numbers and/or status");
    POWSYBL_ASSERT_REF_TRUE(conflictingBusView.getObservabilityArea("C_0", false));
    POWSYBL_ASSERT_REF_TRUE(conflictingBusView.getObservabilityAreaByBus(false).at("C_0"));

    for (const auto& pair : conflictingArea.getBusBreakerView().getObservabilityAreaByBus(false)) {
        POWSYBL_ASSERT_REF_TRUE(pair.second);
    }
}

BOOST_AUTO_TEST_CASE(NBKshouldThrowWhenBusViewInputReferencesUnknownBus) {
    Network network = createNodeBreakerNetwork();

    auto adder = network.getVoltageLevel("C").newExtension<ObservabilityAreaAdder>()
                                .withObservabilityAreaByBusViewBus("UNKNOWN", 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE);

    POWSYBL_ASSERT_THROW(adder.add(), PowsyblException, "Bus-view bus UNKNOWN does not exist");
}

BOOST_AUTO_TEST_CASE(BBKshouldExposeAreasFromBusViewDefinition) {
    Network network = createBusBreakerNetwork();
    VoltageLevel& vlgen = network.getVoltageLevel("VLGEN");
    populateBusBreakerAreaFromBusView(vlgen);
    POWSYBL_ASSERT_REF_TRUE(vlgen.findExtension<ObservabilityArea>());
    auto& ext = vlgen.getExtension<ObservabilityArea>();

    unsigned long n = 1;
    for (const auto& bus : vlgen.getBusView().getBuses()) {
        auto area = ext.getBusView().getObservabilityArea(bus.getId());
        POWSYBL_ASSERT_REF_TRUE(area);
        BOOST_CHECK_EQUAL(n, area.get().getAreaNumber());
        BOOST_CHECK_EQUAL(getStatus(n), area.get().getStatus());

        auto areaTerminals = area.get().getTerminals();
        for (const auto& busTerminal : bus.getConnectedTerminals()) {
            auto it = std::find_if(areaTerminals.begin(), areaTerminals.end(), [&busTerminal](const stdcxx::CReference<Terminal>& terminalRef) {
                return (static_cast<bool>(terminalRef) && stdcxx::areSame(busTerminal, terminalRef.get()));
            });
            BOOST_CHECK(it!=areaTerminals.end());
        }

        for (const auto& busBreakerBusId : vlgen.getBusBreakerView().getBusesIdsFromBusViewBusId(bus.getId())) {
            auto busBreakerArea = ext.getBusBreakerView().getObservabilityArea(busBreakerBusId);
            POWSYBL_ASSERT_REF_TRUE(busBreakerArea);
            BOOST_CHECK_EQUAL(n, busBreakerArea.get().getAreaNumber());
            BOOST_CHECK_EQUAL(getStatus(n), busBreakerArea.get().getStatus());
        }

        for (const auto& terminal : bus.getConnectedTerminals()) {
            auto areaFromTerminal = ext.getObservabilityArea(terminal);
            POWSYBL_ASSERT_REF_TRUE(areaFromTerminal);
            BOOST_CHECK_EQUAL(n, areaFromTerminal.get().getAreaNumber());
            BOOST_CHECK_EQUAL(getStatus(n), areaFromTerminal.get().getStatus());
        }

        n++;
    }

    BOOST_CHECK_EQUAL(boost::size(vlgen.getBusView().getBuses()), ext.getObservabilityAreas().size());
    BOOST_CHECK(ext.isConsistentWithTopology());
}

BOOST_AUTO_TEST_CASE(BBKshouldExposeAreasFromBusBreakerViewDefinition) {
    Network network = createBusBreakerNetwork();
    VoltageLevel& vlgen = network.getVoltageLevel("VLGEN");

    vlgen.newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByBusBreakerViewBuses({"NGEN"}, 10, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .withObservabilityAreaByBusBreakerViewBuses({"TEST"}, 20, ObservabilityArea::ObservabilityStatus::BORDER)
                .withObservabilityAreaByBusBreakerViewBuses({"TEST2"}, 30, ObservabilityArea::ObservabilityStatus::NON_OBSERVABLE)
                .add();
    auto& ext = vlgen.getExtension<ObservabilityArea>();

    BOOST_CHECK_EQUAL(10, ext.getBusBreakerView().getObservabilityArea("NGEN").get().getAreaNumber());
    BOOST_CHECK_EQUAL(20, ext.getBusBreakerView().getObservabilityArea("TEST").get().getAreaNumber());
    BOOST_CHECK_EQUAL(30, ext.getBusBreakerView().getObservabilityArea("TEST2").get().getAreaNumber());
    
    BOOST_CHECK_EQUAL(1, ext.getBusBreakerView().getObservabilityArea("NGEN").get().getBusBreakerData().getBusIds().size());
    BOOST_CHECK(ext.getBusBreakerView().getObservabilityArea("NGEN").get().getBusBreakerData().getBusIds().count("NGEN"));
    BOOST_CHECK_EQUAL(1, ext.getBusBreakerView().getObservabilityArea("TEST").get().getBusBreakerData().getBusIds().size());
    BOOST_CHECK(ext.getBusBreakerView().getObservabilityArea("TEST").get().getBusBreakerData().getBusIds().count("TEST"));
    BOOST_CHECK_EQUAL(1, ext.getBusBreakerView().getObservabilityArea("TEST2").get().getBusBreakerData().getBusIds().size());
    BOOST_CHECK(ext.getBusBreakerView().getObservabilityArea("TEST2").get().getBusBreakerData().getBusIds().count("TEST2"));

    BOOST_CHECK_EQUAL(3, ext.getObservabilityAreas().size());
    BOOST_CHECK(!ext.isConsistentWithTopology());
}

BOOST_AUTO_TEST_CASE(BBKshouldReturnNullForMissingBusBreakerBus) {
    Network network = createBusBreakerNetwork();
    populateBusBreakerAreaFromBusView(network.getVoltageLevel("VLGEN"));
    auto& ext = network.getVoltageLevel("VLGEN").getExtension<ObservabilityArea>();

    POWSYBL_ASSERT_REF_FALSE(ext.getBusBreakerView().getObservabilityArea("UNKNOWN"));
}

BOOST_AUTO_TEST_CASE(BBKshouldExposeBusMapsAndTopologySpecificData) {
    Network network = createBusBreakerNetwork();
    populateBusBreakerAreaFromBusView(network.getVoltageLevel("VLGEN"));
    auto& ext = network.getVoltageLevel("VLGEN").getExtension<ObservabilityArea>();

    auto busBreakerAreas = ext.getBusBreakerView().getObservabilityAreaByBus();

    std::set<std::string> expectedBusbreakerBuses = {"NGEN", "TEST", "TEST2"};
    std::set<std::string> definedBuses;
    for (const auto& pair : busBreakerAreas) {
        definedBuses.emplace(pair.first);
    }
    BOOST_CHECK_EQUAL_COLLECTIONS(expectedBusbreakerBuses.begin(), expectedBusbreakerBuses.end(), definedBuses.begin(), definedBuses.end());

    const auto& ngenArea = busBreakerAreas.at("NGEN");
    //busBreakerAreas map is local and modifying won't affect extension's data
    busBreakerAreas["OTHER"] = stdcxx::cref(ngenArea.get());
    busBreakerAreas = ext.getBusBreakerView().getObservabilityAreaByBus();
    BOOST_CHECK(!busBreakerAreas.count("OTHER"));

    //same as the buses set of an area
    std::set<std::string> busesFromArea = ngenArea.get().getBusBreakerData().getBusIds();
    std::set<std::string> expectedBusbreakerBusesFromArea = {"NGEN", "TEST"};
    BOOST_CHECK_EQUAL_COLLECTIONS(expectedBusbreakerBusesFromArea.begin(), expectedBusbreakerBusesFromArea.end(), busesFromArea.begin(), busesFromArea.end());
    busesFromArea.emplace("OTHER");
    busesFromArea = ngenArea.get().getBusBreakerData().getBusIds();
    BOOST_CHECK_EQUAL_COLLECTIONS(expectedBusbreakerBusesFromArea.begin(), expectedBusbreakerBusesFromArea.end(), busesFromArea.begin(), busesFromArea.end());

    const auto& nodeBreakerData = ngenArea.get().getNodeBreakerData();
    POWSYBL_ASSERT_THROW(nodeBreakerData.getNodes(), PowsyblException, "Not supported in a bus breaker topology");

    POWSYBL_ASSERT_REF_TRUE(ext.getBusView().getObservabilityAreaByBus().at("VLGEN_0"));
    POWSYBL_ASSERT_REF_FALSE(ext.getBusView().getObservabilityArea("UNKNOWN"));
}

BOOST_AUTO_TEST_CASE(BBKshouldThrowForUnsupportedNodeBreakerViewAccess) {
    Network network = createBusBreakerNetwork();
    populateBusBreakerAreaFromBusView(network.getVoltageLevel("VLGEN"));
    auto& ext = network.getVoltageLevel("VLGEN").getExtension<ObservabilityArea>();

    const auto& nodeBreakerView = ext.getNodeBreakerView();
    POWSYBL_ASSERT_THROW(nodeBreakerView.getObservabilityAreaByNode(), PowsyblException, "Not supported in a bus breaker topology");
    POWSYBL_ASSERT_THROW(nodeBreakerView.getObservabilityArea(0), PowsyblException, "Not supported in a bus breaker topology");
}

BOOST_AUTO_TEST_CASE(BBKshouldHandleTopologyAndStructureDriftInBusViewLookups) {
    Network network = createBusBreakerNetwork();
    VoltageLevel& vlgen = network.getVoltageLevel("VLGEN");
    populateBusBreakerAreaFromBusView(vlgen);
    auto& ext = vlgen.getExtension<ObservabilityArea>();

    //close switch
    vlgen.getBusBreakerView().getSwitch("TEST2_SW").get().setOpen(false);
    const auto& extBusView = ext.getBusView();
    
    POWSYBL_ASSERT_THROW(extBusView.getObservabilityArea("VLGEN_0"), PowsyblException, "Inconsistent observability areas: bus VLGEN_0 is associated to different area numbers and/or status");

    const auto& survivingArea = extBusView.getObservabilityArea("VLGEN_0", false);
    POWSYBL_ASSERT_REF_TRUE(survivingArea);

    BOOST_CHECK(std::set<unsigned long>({1, 2}).count(survivingArea.get().getAreaNumber()));
    BOOST_CHECK_EQUAL(1, extBusView.getObservabilityAreaByBus(false).size());
    BOOST_CHECK(std::set<unsigned long>({1, 2}).count(extBusView.getObservabilityAreaByBus(false).at("VLGEN_0").get().getAreaNumber()));

    //removeSwitches
    vlgen.getBusBreakerView().removeSwitch("TEST_SW");
    vlgen.getBusBreakerView().removeSwitch("TEST2_SW");
    vlgen.getBusBreakerView().removeBus("TEST");
    vlgen.getTopologyModel().invalidateCache();

    POWSYBL_ASSERT_THROW(extBusView.getObservabilityArea("VLGEN_0"), PowsyblException, "Inconsistent observability areas: bus TEST does not exist anymore in bus-breaker view");

    const auto& areaAfterRemoval = ext.getBusView().getObservabilityArea("VLGEN_0", false);
    POWSYBL_ASSERT_REF_TRUE(areaAfterRemoval);
    BOOST_CHECK_EQUAL(1, areaAfterRemoval.get().getAreaNumber());
    BOOST_CHECK_EQUAL(ObservabilityArea::ObservabilityStatus::BORDER, areaAfterRemoval.get().getStatus());
    BOOST_CHECK(!ext.isConsistentWithTopology());
}

BOOST_AUTO_TEST_CASE(BBKshouldThrowWhenBusViewInputReferencesUnknownBus) {
    Network network = createBusBreakerNetwork();
    auto observabilityAreaAdder = network.getVoltageLevel("VLGEN")
                .newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByBusViewBus("UNKNOWN", 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE);
    POWSYBL_ASSERT_THROW(observabilityAreaAdder.add(), PowsyblException, "Bus-view bus UNKNOWN does not exist");
}

BOOST_FIXTURE_TEST_CASE(NodeBreakerSerializerTest, test::ResourceFixture) {
    Network network = ::powsybl::network::FictitiousSwitchFactory::create();
    network.setCaseDate(stdcxx::DateTime::parse("2013-01-15T18:45:00.000+01:00"));

    network.getVoltageLevel("C").newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByNodes({0, 1, 2, 3, 4}, 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .add();
    network.getVoltageLevel("N").newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByNodes({0}, 0, ObservabilityArea::ObservabilityStatus::NON_OBSERVABLE)
                .withObservabilityAreaByNodes({6}, 2, ObservabilityArea::ObservabilityStatus::BORDER)
                .withObservabilityAreaByNodes({1, 7, 8, 9, 10, 15, 16, 17, 18, 19, 20, 21, 22}, 2, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .add();

    const std::string& networkStrRef1 = ResourceFixture::getResource("/nbObservabilityAreaRef1.xml");
    const std::string& networkStrRef2 = ResourceFixture::getResource("/nbObservabilityAreaRef2.xml");
    const std::string& networkStrRef3 = ResourceFixture::getResource("/nbObservabilityAreaRef3.xml");

    test::converter::RoundTrip::runXml(network, networkStrRef1);

    // Topology modification
    network.getSwitch("F").setOpen(true);
    test::converter::RoundTrip::runXml(network, networkStrRef2);

    // Structure modification
    network.getSwitch("F").setOpen(false);
    network.getVoltageLevel("C").getNodeBreakerView().removeSwitch("H");
    network.getVoltageLevel("C").getTopologyModel().invalidateCache();
    test::converter::RoundTrip::runXml(network, networkStrRef3);

}

BOOST_FIXTURE_TEST_CASE(BusBreakerSerializerTest, test::ResourceFixture) {
    Network network = ::powsybl::network::EurostagFactory::createTutorial1Network();
    network.setCaseDate(stdcxx::DateTime::parse("2013-01-15T18:45:00.000+01:00"));
    network.getVoltageLevel("VLGEN").newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByBusViewBus("VLGEN_0", 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .add();
    network.getVoltageLevel("VLHV1").newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByBusViewBus("VLHV1_0", 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .add();
    VoltageLevel& vlhv2 = network.getVoltageLevel("VLHV2");
    vlhv2.getBusBreakerView().newBus().setId("test").add();
    vlhv2.newLoad().setId("load").setP0(1.0).setQ0(0.0).setBus("test").add();
    vlhv2.getBusBreakerView().newSwitch().setBus1("NHV2").setBus2("test").setOpen(false).setId("sw").add();
    vlhv2.newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByBusBreakerViewBuses({"NHV2"}, 1, ObservabilityArea::ObservabilityStatus::BORDER)
                .withObservabilityAreaByBusBreakerViewBuses({"test"}, 0, ObservabilityArea::ObservabilityStatus::NON_OBSERVABLE)
                .add();
    VoltageLevel& vlload = network.getVoltageLevel("VLLOAD");
    vlload.getBusBreakerView().newBus().setId("test2").add();
    vlload.getBusBreakerView().newSwitch().setId("sw2").setOpen(false).setBus1("NLOAD").setBus2("test2").add();
    vlload.newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByBusViewBus("VLLOAD_0", 0, ObservabilityArea::ObservabilityStatus::NON_OBSERVABLE)
                .add();

    const std::string& networkStrRef1 = ResourceFixture::getResource("/bbObservabilityAreaRef1.xml");
    const std::string& networkStrRef2 = ResourceFixture::getResource("/bbObservabilityAreaRef2.xml");
    const std::string& networkStrRef3 = ResourceFixture::getResource("/bbObservabilityAreaRef3.xml");
    test::converter::RoundTrip::runXml(network, networkStrRef1);

    // Topology modification
    network.getSwitch("sw").setOpen(true);
    test::converter::RoundTrip::runXml(network, networkStrRef2);

    // Structure modification
    network.getLoad("load").remove();
    vlhv2.getBusBreakerView().removeSwitch("sw");
    vlhv2.getBusBreakerView().removeBus("test");
    vlhv2.getTopologyModel().invalidateCache();
    test::converter::RoundTrip::runXml(network, networkStrRef3);

}

BOOST_FIXTURE_TEST_CASE(CalculatedBusBranchSerializerTest, test::ResourceFixture) {
    Network network = ::powsybl::network::EurostagFactory::createTutorial1Network();
    network.setCaseDate(stdcxx::DateTime::parse("2013-01-15T18:45:00.000+01:00"));

    network.getVoltageLevel("VLGEN").newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByBusViewBus("VLGEN_0", 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .add();

    std::string filenameRef = "calculatedBusBranchObservabilityAreaRef1.xml";
    const std::string& expected = ResourceFixture::getResource(filenameRef);
    converter::ExportOptions options;
    options.setVersion(converter::xml::IidmXmlVersion::CURRENT_IIDM_XML_VERSION().toString("."))
                .setTopologyLevel(TopologyLevel::BUS_BRANCH);

    const auto& writerBusBranch = [&options](const Network& n, std::ostream& stream) {
        Network::writeXml(stdcxx::format("%1%.xiidm", n.getId()), stream, n, options);
    };

    test::converter::RoundTrip::writeXmlTest(network, writerBusBranch, expected);

    Network networkCalculatedBusBranch = Network::readXml(ResourceFixture::getResourcePath(filenameRef));
    //in read network "VLGEN_0" is now a busbreaker view bus:
    auto& area = networkCalculatedBusBranch.getVoltageLevel("VLGEN").getExtension<ObservabilityArea>();
    const auto& busViewAreaBus = area.getBusView().getObservabilityArea("VLGEN_0");
    const auto& busbreakerViewAreaBus = area.getBusBreakerView().getObservabilityArea("VLGEN_0");
    POWSYBL_ASSERT_REF_FALSE(busViewAreaBus);
    POWSYBL_ASSERT_REF_TRUE(busbreakerViewAreaBus);
    BOOST_CHECK(busbreakerViewAreaBus.get().getBusBreakerData().getBusIds().count("VLGEN_0"));

}

BOOST_FIXTURE_TEST_CASE(CalculatedBusBreakerSerializerTest, test::ResourceFixture) {
    Network network = ::powsybl::network::FictitiousSwitchFactory::create();
    network.setCaseDate(stdcxx::DateTime::parse("2013-01-15T18:45:00.000+01:00"));
    network.getVoltageLevel("C").newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByNodes({0, 1, 2, 3, 4}, 1, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .add();
    network.getVoltageLevel("N").newExtension<ObservabilityAreaAdder>()
                .withObservabilityAreaByNodes({0}, 0, ObservabilityArea::ObservabilityStatus::NON_OBSERVABLE)
                .withObservabilityAreaByNodes({6}, 2, ObservabilityArea::ObservabilityStatus::BORDER)
                .withObservabilityAreaByNodes({1, 7, 8, 9, 10, 15, 16, 17, 18, 19, 20, 21, 22}, 2, ObservabilityArea::ObservabilityStatus::OBSERVABLE)
                .add();

    std::string filenameRef = "calculatedBusBreakerObservabilityAreaRef1.xml";
    const std::string& expected = ResourceFixture::getResource(filenameRef);
    converter::ExportOptions options;
    options.setVersion(converter::xml::IidmXmlVersion::CURRENT_IIDM_XML_VERSION().toString("."))
                .setTopologyLevel(TopologyLevel::BUS_BREAKER);

    const auto& writerBusBreaker = [&options](const Network& n, std::ostream& stream) {
        Network::writeXml(stdcxx::format("%1%.xiidm", n.getId()), stream, n, options);
    };

    test::converter::RoundTrip::writeXmlTest(network, writerBusBreaker, expected);

    Network networkCalculatedBusBreaker = Network::readXml(ResourceFixture::getResourcePath(filenameRef));
    //Read network is now in BusBrekaer topology:
    auto& area = networkCalculatedBusBreaker.getVoltageLevel("C").getExtension<ObservabilityArea>();
    const auto& charac = area.getBusBreakerView().getObservabilityArea("C_0");
    POWSYBL_ASSERT_REF_TRUE(charac);
    auto busIds = charac.get().getBusBreakerData().getBusIds();
    BOOST_CHECK(busIds.count("C_0"));
    BOOST_CHECK(busIds.count("C_2"));
    BOOST_CHECK(busIds.count("C_4"));

    POWSYBL_ASSERT_THROW(area.getNodeBreakerView().getObservabilityAreaByNode(), PowsyblException, "Not supported in a bus breaker topology");
}

BOOST_AUTO_TEST_SUITE_END()

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

