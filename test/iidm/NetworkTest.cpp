/**
 * Copyright (c) 2017, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <boost/test/unit_test.hpp>

#include <powsybl/iidm/ActivePowerLimits.hpp>
#include <powsybl/iidm/BoundaryLine.hpp>
#include <powsybl/iidm/BoundaryLineAdder.hpp>
#include <powsybl/iidm/Bus.hpp>
#include <powsybl/iidm/CurrentLimitsAdder.hpp>
#include <powsybl/iidm/Enum.hpp>
#include <powsybl/iidm/Generator.hpp>
#include <powsybl/iidm/Line.hpp>
#include <powsybl/iidm/LineAdder.hpp>
#include <powsybl/iidm/Load.hpp>
#include <powsybl/iidm/LoadAdder.hpp>
#include <powsybl/iidm/Network.hpp>
#include <powsybl/iidm/OperationalLimitsGroup.hpp>
#include <powsybl/iidm/Substation.hpp>
#include <powsybl/iidm/Switch.hpp>
#include <powsybl/iidm/TieLine.hpp>
#include <powsybl/iidm/TieLineAdder.hpp>
#include <powsybl/iidm/TwoWindingsTransformer.hpp>
#include <powsybl/iidm/TwoWindingsTransformerAdder.hpp>
#include <powsybl/iidm/ValidationException.hpp>

#include <powsybl/logging/ContainerLogger.hpp>
#include <powsybl/logging/LogMessage.hpp>

#include <powsybl/iidm/util/Networks.hpp>

#include <powsybl/network/EurostagFactory.hpp>
#include <powsybl/network/ScadaNetworkFactory.hpp>

#include <powsybl/stdcxx/exception.hpp>
#include <powsybl/stdcxx/memory.hpp>

#include <powsybl/test/AssertionUtils.hpp>

#include "NetworkExtension.hpp"
#include "NetworkFactory.hpp"

namespace powsybl {

namespace iidm {

Network createTestNodeBreakerNetwork() {
    Network network2("test2", "test2");
    Substation& substation = network2.newSubstation()
        .setId("S4")
        .setName("S4_NAME")
        .setCountry(Country::FR)
        .setTso("TSO")
        .add();

    VoltageLevel& voltageLevel = substation.newVoltageLevel()
        .setId("VL5")
        .setName("VL5_NAME")
        .setTopologyKind(TopologyKind::NODE_BREAKER)
        .setNominalV(225.0)
        .setLowVoltageLimit(200.0)
        .setHighVoltageLimit(260.0)
        .add();

    voltageLevel.getNodeBreakerView().newBusbarSection()
        .setId("BBS1")
        .setName("BBS1_NAME")
        .setNode(0)
        .add();

    voltageLevel.getNodeBreakerView().newBreaker()
        .setId("BK")
        .setName("BK_NAME")
        .setNode1(0)
        .setNode2(1)
        .setOpen(false)
        .setRetained(true)
        .setFictitious(false)
        .add();

    voltageLevel.newLoad()
        .setId("LOAD3")
        .setNode(1)
        .setP0(600.0)
        .setQ0(200.0)
        .add();

    voltageLevel.getNodeBreakerView().newInternalConnection()
        .setNode1(1)
        .setNode2(2)
        .add();

    voltageLevel.getNodeBreakerView().newDisconnector()
        .setId("DIS1")
        .setName("DIS1_NAME")
        .setNode1(2)
        .setNode2(3)
        .setOpen(false)
        .setRetained(true)
        .setFictitious(false)
        .add();

    voltageLevel.newLoad()
        .setId("LOAD4")
        .setNode(3)
        .setP0(700.0)
        .setQ0(300.0)
        .add();

    voltageLevel.getNodeBreakerView().newSwitch()
        .setId("LBS1")
        .setName("LBS1_NAME")
        .setKind(SwitchKind::LOAD_BREAK_SWITCH)
        .setNode1(3)
        .setNode2(4)
        .setOpen(false)
        .setRetained(true)
        .setFictitious(false)
        .add();

    voltageLevel.newLoad()
        .setId("LOAD5")
        .setNode(4)
        .setP0(800.0)
        .setQ0(400.0)
        .add();

    return network2;
}

BOOST_AUTO_TEST_SUITE(NetworkTestSuite)

BOOST_AUTO_TEST_CASE(constructor) {
    POWSYBL_ASSERT_THROW(Network("", ""), PowsyblException, "Invalid id");
    Network networkNoFormat("id", "");
    BOOST_CHECK_EQUAL("id", networkNoFormat.getId());
    BOOST_CHECK_EQUAL("id", networkNoFormat.getOptionalName());
    BOOST_CHECK(networkNoFormat.getSourceFormat().empty());

    Network network("id", "sourceFormat");
    BOOST_CHECK_EQUAL("id", network.getId());
    BOOST_CHECK_EQUAL("id", network.getOptionalName());
    BOOST_CHECK_EQUAL("sourceFormat", network.getSourceFormat());
    BOOST_CHECK_EQUAL(0, network.getForecastDistance());

    stdcxx::DateTime caseDate = stdcxx::DateTime::parse("2013-01-15T18:45:00.000+01:00");
    network.setCaseDate(caseDate);
    BOOST_CHECK_EQUAL(caseDate, network.getCaseDate());

    const auto& cNetwork = network;
    BOOST_TEST(stdcxx::areSame(network, network.getNetwork()));
    BOOST_TEST(stdcxx::areSame(cNetwork, cNetwork.getNetwork()));
}


BOOST_AUTO_TEST_CASE(renameIdentifiableTest) {

    Network n("networkId", "");
    n.addAlias("networkAlias1");
    n.addAlias("networkAlias2");

    Substation& substation = n.newSubstation()
        .setId("S1")
        .setName("S1_NAME")
        .setCountry(Country::FR)
        .setTso("TSO")
        .add();

    VoltageLevel& vl1 = substation.newVoltageLevel()
        .setId("VL1")
        .setName("VL1_NAME")
        .setTopologyKind(TopologyKind::BUS_BREAKER)
        .setNominalV(380.0)
        .setLowVoltageLimit(340.0)
        .setHighVoltageLimit(420.0)
        .add();

    vl1.addAlias("vlAlias");

    POWSYBL_ASSERT_THROW(n.setId(""), PowsyblException, "Invalid id ''");
    POWSYBL_ASSERT_THROW(n.setId("VL1"), PowsyblException, "Object 'VL1' already exists (powsybl::iidm::VoltageLevel)");
    POWSYBL_ASSERT_THROW(n.setId("vlAlias"), PowsyblException, "Object 'vlAlias' already exists (powsybl::iidm::VoltageLevel)");

    //reapply the same id : does nothing
    n.setId("networkId");

    //set new id :
    n.setId("newId");
    //Identifiable inner id updated:
    BOOST_CHECK_EQUAL(n.getId(), "newId");

    //Network Index updated:
    //n cannot be found by its "old" id, but by its new one, or its aliases
    POWSYBL_ASSERT_REF_FALSE(n.find("networkId"));
    POWSYBL_ASSERT_REF_TRUE(n.find("newId"));
    POWSYBL_ASSERT_REF_TRUE(n.find("networkAlias1"));
    POWSYBL_ASSERT_REF_TRUE(n.find("networkAlias2"));
    BOOST_TEST(stdcxx::areSame(n, n.find("newId").get()));
    BOOST_TEST(stdcxx::areSame(n, n.find("networkAlias1").get()));
    BOOST_TEST(stdcxx::areSame(n, n.find("networkAlias2").get()));
    BOOST_TEST(stdcxx::areSame(n, n.getIdentifiable("newId")));
    BOOST_TEST(stdcxx::areSame(n, n.getIdentifiable("networkAlias1")));

    //References to the modified identifiable are not modified and still valid:
    BOOST_TEST(stdcxx::areSame(n.find("VL1").get(), vl1));
    BOOST_TEST(stdcxx::areSame(n, vl1.getNetwork()));

}

BOOST_AUTO_TEST_CASE(move) {
    Network n1("id", "test");
    Substation& s1 = n1.newSubstation()
        .setId("S1")
        .add();

    n1.getVariantManager().cloneVariant(VariantManager::getInitialVariantId(), "variant2");
    n1.getVariantManager().setWorkingVariant("variant2");

    Network n2 = std::move(n1);

    BOOST_TEST(stdcxx::areSame(n2, s1.getNetwork()));
    BOOST_TEST(1, n2.getSubstationCount());
    BOOST_TEST(2, n2.getVariantManager().getVariantArraySize());
    BOOST_TEST("variant2", n2.getVariantManager().getWorkingVariantId());
}

BOOST_AUTO_TEST_CASE(forecastDistance) {
    Network network("id", "test");

    POWSYBL_ASSERT_THROW(network.setForecastDistance(-1), ValidationException, "Network 'id': Forecast distance is < 0");
    BOOST_TEST(stdcxx::areSame(network, network.setForecastDistance(1)));
    BOOST_CHECK_EQUAL(1, network.getForecastDistance());
}

BOOST_AUTO_TEST_CASE(fictitious) {
    Network network("id", "test");

    BOOST_CHECK(!network.isFictitious());
    network.setFictitious(true);
    BOOST_CHECK(network.isFictitious());
    network.setFictitious(false);
    BOOST_CHECK(!network.isFictitious());
}

BOOST_AUTO_TEST_CASE(country) {
    Network network = createSwitchBBKNetwork();

    BOOST_CHECK_EQUAL(4, network.getSubstationCount());
    BOOST_CHECK_EQUAL(2, network.getCountryCount());

    const std::set<Country>& countries = { Country::ES, Country::FR };
    BOOST_CHECK(countries == network.getCountries());

    network.getSubstation("S2").setCountry(stdcxx::optional<Country>());
    BOOST_CHECK_EQUAL(1, network.getCountryCount());
}

BOOST_AUTO_TEST_CASE(getConnectablesTest) {
    Network network = createSwitchBBKNetwork();
    const Network& cNetwork = network;

    BOOST_CHECK_EQUAL(2, boost::size(network.getConnectables<Load>()));
    BOOST_CHECK_EQUAL(2, boost::size(cNetwork.getConnectables<Load>()));
    BOOST_CHECK_EQUAL(2UL, network.getConnectableCount<Load>());

    BOOST_CHECK_EQUAL(1, boost::size(network.getConnectables<Line>()));
    BOOST_CHECK_EQUAL(1, boost::size(cNetwork.getConnectables<Line>()));
    BOOST_CHECK_EQUAL(1UL, network.getConnectableCount<Line>());

    BOOST_CHECK_EQUAL(3, boost::size(network.getConnectables<BoundaryLine>()));
    BOOST_CHECK_EQUAL(3, boost::size(cNetwork.getConnectables<BoundaryLine>()));
    BOOST_CHECK_EQUAL(3UL, network.getConnectableCount<BoundaryLine>());

    BOOST_CHECK_EQUAL(1, boost::size(network.getConnectables<TwoWindingsTransformer>()));
    BOOST_CHECK_EQUAL(1, boost::size(cNetwork.getConnectables<TwoWindingsTransformer>()));
    BOOST_CHECK_EQUAL(1UL, network.getConnectableCount<TwoWindingsTransformer>());

    BOOST_CHECK_EQUAL(5, boost::size(network.getConnectables<Injection>()));
    BOOST_CHECK_EQUAL(5, boost::size(cNetwork.getConnectables<Injection>()));
    BOOST_CHECK_EQUAL(5UL, network.getConnectableCount<Injection>());

    BOOST_CHECK_EQUAL(7UL, boost::size(network.getConnectables()));
    BOOST_CHECK_EQUAL(7UL, boost::size(cNetwork.getConnectables()));
    BOOST_CHECK_EQUAL(7UL, network.getConnectableCount());

    BOOST_CHECK_EQUAL(2UL, boost::size(network.getConnectables<AbstractConnectableBranch>()));
    BOOST_CHECK_EQUAL(2UL, boost::size(cNetwork.getConnectables<AbstractConnectableBranch>()));
    BOOST_CHECK_EQUAL(2UL, network.getConnectableCount<AbstractConnectableBranch>());

    BOOST_CHECK_EQUAL(0, boost::size(network.getConnectables<ThreeWindingsTransformer>()));
    BOOST_CHECK_EQUAL(0, boost::size(cNetwork.getConnectables<ThreeWindingsTransformer>()));
    BOOST_CHECK_EQUAL(0UL, network.getConnectableCount<ThreeWindingsTransformer>());
}

BOOST_AUTO_TEST_CASE(getConnectableTest) {
    Network n = powsybl::network::EurostagFactory::createTutorial1Network();
    BOOST_CHECK_EQUAL(6, n.getConnectableCount());
    Identifiable& gen = n.get("GEN");
    BOOST_CHECK(stdcxx::isInstanceOf<Connectable>(gen));
    BOOST_CHECK(stdcxx::isInstanceOf<Generator>(gen));
    BOOST_CHECK_EQUAL("GEN", gen.getId());

}

BOOST_AUTO_TEST_CASE(branch) {
    Network network = createSwitchBBKNetwork();
    const Network& cNetwork = network;

    BOOST_CHECK_EQUAL(3, cNetwork.getBranchCount());
    POWSYBL_ASSERT_THROW(cNetwork.getBranch("UNKNOWN"), PowsyblException, "Unable to find to the identifiable 'UNKNOWN'");
    POWSYBL_ASSERT_THROW(network.getBranch("UNKNOWN"), PowsyblException, "Unable to find to the identifiable 'UNKNOWN'");
    POWSYBL_ASSERT_THROW(cNetwork.getBranch("BL1"), PowsyblException, "Identifiable 'BL1' is not a powsybl::iidm::Branch");
    POWSYBL_ASSERT_THROW(network.getBranch("BL1"), PowsyblException, "Identifiable 'BL1' is not a powsybl::iidm::Branch");
    BOOST_CHECK_NO_THROW(cNetwork.getBranch("TL_VL1_VL3"));
    BOOST_CHECK_NO_THROW(network.getBranch("TL_VL1_VL3"));

    BOOST_CHECK_EQUAL(boost::size(network.getBranches()), boost::size(cNetwork.getBranches()));
    BOOST_CHECK_EQUAL(boost::size(network.getLines()), boost::size(cNetwork.getLines()));
    BOOST_CHECK_EQUAL(boost::size(network.getTieLines()), boost::size(cNetwork.getTieLines()));
    BOOST_CHECK_EQUAL(boost::size(network.getTwoWindingsTransformers()), boost::size(cNetwork.getTwoWindingsTransformers()));

    unsigned long lineCount = cNetwork.getLineCount();
    unsigned long branchCount = cNetwork.getBranchCount();
    unsigned long tieLineCount = cNetwork.getTieLineCount();
    BOOST_CHECK_EQUAL(lineCount + cNetwork.getTwoWindingsTransformerCount() + tieLineCount, branchCount);

    unsigned long lineLoopCount = boost::size(network.getLines());
    unsigned long branchLoopCount = boost::size(network.getBranches());
    unsigned long tielineLoopCount = boost::size(network.getTieLines());
    BOOST_CHECK_EQUAL(lineLoopCount, lineCount);
    BOOST_CHECK_EQUAL(branchLoopCount, branchCount);
    BOOST_CHECK_EQUAL(tielineLoopCount, tieLineCount);
}

BOOST_AUTO_TEST_CASE(views) {
    //BusBreaker
    Network network1 = createSwitchBBKNetwork();
    BOOST_CHECK_EQUAL(2, network1.getSwitchCount());
    BOOST_CHECK_EQUAL(2, network1.getBusBreakerView().getSwitchCount());
    auto switches = network1.getBusBreakerView().getSwitches();
    BOOST_CHECK_EQUAL(network1.getBusBreakerView().getSwitchCount(), boost::size(switches));
    POWSYBL_ASSERT_REF_TRUE(network1.getBusBreakerView().getBus("VL1_BUS1"));
    POWSYBL_ASSERT_REF_FALSE(network1.getBusBreakerView().getBus("UNKNOWN"));
    BOOST_CHECK_EQUAL(6, network1.getBusBreakerView().getBusCount());
    auto buses = network1.getBusBreakerView().getBuses();
    BOOST_CHECK_EQUAL(6, boost::size(buses));

    BOOST_CHECK_EQUAL(4, network1.getBusView().getBusCount());
    buses = network1.getBusView().getBuses();
    BOOST_CHECK_EQUAL(4, boost::size(buses));
    POWSYBL_ASSERT_REF_TRUE(network1.getBusView().getBus("VL1_0"));
    POWSYBL_ASSERT_REF_FALSE(network1.getBusView().getBus("UNKNOWN"));
    POWSYBL_ASSERT_THROW(network1.getSwitch("UNKNOWN"), PowsyblException, "Unable to find to the identifiable 'UNKNOWN'");
    POWSYBL_ASSERT_THROW(network1.getSwitch("BL1"), PowsyblException, "Identifiable 'BL1' is not a powsybl::iidm::Switch");
    BOOST_CHECK_NO_THROW(network1.getSwitch("SW1"));

    network1.getSwitch("SW1").setOpen(true);
    network1.getSwitch("SW2").setOpen(true);
    const Network& cNetwork1 = network1;
    BOOST_CHECK_EQUAL(2, cNetwork1.getSwitchCount());
    BOOST_CHECK_EQUAL(2, cNetwork1.getBusBreakerView().getSwitchCount());
    const auto& cSwitches = cNetwork1.getBusBreakerView().getSwitches();
    BOOST_CHECK_EQUAL(cNetwork1.getBusBreakerView().getSwitchCount(), boost::size(cSwitches));
    POWSYBL_ASSERT_REF_TRUE(cNetwork1.getBusBreakerView().getBus("VL1_BUS1"));
    POWSYBL_ASSERT_REF_FALSE(cNetwork1.getBusBreakerView().getBus("UNKNOWN"));
    BOOST_CHECK_EQUAL(6, cNetwork1.getBusBreakerView().getBusCount());
    const auto& cBuses = cNetwork1.getBusBreakerView().getBuses();
    BOOST_CHECK_EQUAL(6, boost::size(cBuses));

    BOOST_CHECK_EQUAL(5, cNetwork1.getBusView().getBusCount());
    const auto& cBuses2 = cNetwork1.getBusView().getBuses();
    BOOST_CHECK_EQUAL(5, boost::size(cBuses2));
    POWSYBL_ASSERT_REF_TRUE(cNetwork1.getBusView().getBus("VL1_0"));
    POWSYBL_ASSERT_REF_FALSE(cNetwork1.getBusView().getBus("UNKNOWN"));

    //NodeBreaker
    Network network2 = createTestNodeBreakerNetwork();
    BOOST_CHECK_EQUAL(3, network2.getSwitchCount());
    BOOST_CHECK_EQUAL(3, network2.getBusBreakerView().getSwitchCount());
    switches = network2.getBusBreakerView().getSwitches();
    BOOST_CHECK_EQUAL(network2.getBusBreakerView().getSwitchCount(), boost::size(switches));
    POWSYBL_ASSERT_REF_TRUE(network2.getBusBreakerView().getBus("VL5_0"));
    POWSYBL_ASSERT_REF_FALSE(network2.getBusBreakerView().getBus("UNKNOWN"));
    BOOST_CHECK_EQUAL(4, network2.getBusBreakerView().getBusCount());
    buses = network2.getBusBreakerView().getBuses();
    BOOST_CHECK_EQUAL(4, boost::size(buses));

    BOOST_CHECK_EQUAL(1, network2.getBusView().getBusCount());
    buses = network2.getBusView().getBuses();
    BOOST_CHECK_EQUAL(1, boost::size(buses));
    POWSYBL_ASSERT_REF_TRUE(network2.getBusView().getBus("VL5_0"));
    POWSYBL_ASSERT_REF_FALSE(network2.getBusView().getBus("UNKNOWN"));
    POWSYBL_ASSERT_THROW(network2.getSwitch("UNKNOWN"), PowsyblException, "Unable to find to the identifiable 'UNKNOWN'");
    POWSYBL_ASSERT_THROW(network2.getSwitch("BBS1"), PowsyblException, "Identifiable 'BBS1' is not a powsybl::iidm::Switch");
    BOOST_CHECK_NO_THROW(network2.getSwitch("BK"));

    network2.getSwitch("BK").setOpen(true);
    network2.getSwitch("DIS1").setOpen(true);
    network2.getSwitch("LBS1").setOpen(true);
    const Network& cNetwork2 = network2;
    BOOST_CHECK_EQUAL(3, cNetwork2.getSwitchCount());
    BOOST_CHECK_EQUAL(3, cNetwork2.getBusBreakerView().getSwitchCount());
    const auto& cSwitches2 = cNetwork2.getBusBreakerView().getSwitches();
    BOOST_CHECK_EQUAL(cNetwork2.getBusBreakerView().getSwitchCount(), boost::size(cSwitches2));
    POWSYBL_ASSERT_REF_TRUE(cNetwork2.getBusBreakerView().getBus("VL5_0"));
    POWSYBL_ASSERT_REF_FALSE(cNetwork2.getBusBreakerView().getBus("UNKNOWN"));
    BOOST_CHECK_EQUAL(4, cNetwork2.getBusBreakerView().getBusCount());
    const auto& cBuses3 = cNetwork2.getBusBreakerView().getBuses();
    BOOST_CHECK_EQUAL(4, boost::size(cBuses3));

    BOOST_CHECK_EQUAL(0, cNetwork2.getBusView().getBusCount());
    const auto& cBuses4 = cNetwork2.getBusView().getBuses();
    BOOST_CHECK_EQUAL(0, boost::size(cBuses4));
    POWSYBL_ASSERT_REF_FALSE(cNetwork2.getBusView().getBus("UNKNOWN"));
}
 
BOOST_AUTO_TEST_CASE(Properties) {
    Network n("test", "test");

    BOOST_TEST(!n.hasProperty());
    BOOST_TEST(!n.hasProperty("unknown"));
    BOOST_CHECK_EQUAL(0UL, boost::size(n.getPropertyNames()));

    n.setProperty("key1", "value1");
    n.setProperty("key2", "value2");
    BOOST_TEST(n.hasProperty());
    BOOST_CHECK_EQUAL(2UL, boost::size(n.getPropertyNames()));

    BOOST_CHECK_EQUAL("value1", n.getProperty("key1"));

    POWSYBL_ASSERT_THROW(n.getProperty("key3"), stdcxx::PropertyNotFoundException, "Property key3 does not exist");
    BOOST_CHECK_EQUAL("value3", n.getProperty("key3", "value3"));

    BOOST_CHECK_EQUAL(2, boost::size(n.getPropertyNames()));
    BOOST_CHECK(n.removeProperty("key2"));
    BOOST_CHECK_EQUAL(1, boost::size(n.getPropertyNames()));

    BOOST_CHECK(!n.hasProperty("key2"));

    BOOST_CHECK(!n.removeProperty("badKey"));
}

BOOST_AUTO_TEST_CASE(MultiVariant) {
    Network n("test", "test");
    n.addExtension(stdcxx::make_unique<NetworkExtension>(n, true));

    auto& ext = n.getExtension<NetworkExtension>();
    n.getVariantManager().cloneVariant(VariantManager::getInitialVariantId(), {"v1", "v2"});

    n.getVariantManager().setWorkingVariant("v1");
    ext.setValue(false);
    BOOST_CHECK_EQUAL(false, ext.getValue());

    n.getVariantManager().setWorkingVariant("v2");
    BOOST_CHECK_EQUAL(true, ext.getValue());
    n.getVariantManager().removeVariant("v2");

    n.getVariantManager().cloneVariant("v1", "v2");
    n.getVariantManager().setWorkingVariant("v2");
    BOOST_CHECK_EQUAL(false, ext.getValue());
}

BOOST_AUTO_TEST_CASE(NullSubstationTestNBK) {
    Network network("test", "test");
    VoltageLevel& voltageLevel = network.newVoltageLevel()
        .setId("VL")
        .setTopologyKind(TopologyKind::NODE_BREAKER)
        .setNominalV(340.0)
        .add();
    BOOST_CHECK(!voltageLevel.getSubstation());
}

BOOST_AUTO_TEST_CASE(NullSubstationTestBBK) {
    Network network("test", "test");
    VoltageLevel& voltageLevel = network.newVoltageLevel()
        .setId("VL")
        .setTopologyKind(TopologyKind::BUS_BREAKER)
        .setNominalV(340.0)
        .add();
    BOOST_CHECK(!voltageLevel.getSubstation());
}

BOOST_AUTO_TEST_CASE(GetNodesByBus) {
    Network network = createNetworkTest1();

    VoltageLevel& vl = network.getVoltageLevel("voltageLevel1");
    BOOST_CHECK_EQUAL("voltageLevel1",vl.getId());
    VoltageLevel::NodeBreakerView& topology = vl.getNodeBreakerView();
    
    BOOST_CHECK(!topology.hasFictitiousP0());
    BOOST_CHECK(!topology.hasFictitiousQ0());
    BOOST_CHECK(std::isnan(topology.getFictitiousP0(0)));
    BOOST_CHECK(std::isnan(topology.getFictitiousQ0(0)));
    topology.setFictitiousP0(0, 1.0).setFictitiousQ0(0, 2.0);
    BOOST_CHECK(topology.hasFictitiousP0());
    BOOST_CHECK(topology.hasFictitiousQ0());
    BOOST_CHECK_CLOSE(1.0, topology.getFictitiousP0(0), std::numeric_limits<double>::epsilon());
    BOOST_CHECK_CLOSE(2.0, topology.getFictitiousQ0(0), std::numeric_limits<double>::epsilon());

    const auto& nodesByBus = Networks::getNodesByBus(vl);
    BOOST_CHECK_CLOSE(1.0, topology.getTerminal(0).get().getBusView().getBus().get().getFictitiousP0(), std::numeric_limits<double>::epsilon());
    BOOST_CHECK_CLOSE(2.0, topology.getTerminal(0).get().getBusView().getBus().get().getFictitiousQ0(), std::numeric_limits<double>::epsilon());
    for (const auto& pair : nodesByBus) {
        if (pair.second.find(0)!=pair.second.end()) {
            BOOST_CHECK_CLOSE(1.0, vl.getBusView().getBus(pair.first).get().getFictitiousP0(), std::numeric_limits<double>::epsilon());
            BOOST_CHECK_CLOSE(2.0, vl.getBusView().getBus(pair.first).get().getFictitiousQ0(), std::numeric_limits<double>::epsilon());
        }
    }
    topology.setFictitiousP0(0, 0.0).setFictitiousQ0(0,0.0);
    //now setting fictitious P0 and Q0 to 0.0, actually remove the values
    BOOST_CHECK(std::isnan(topology.getFictitiousP0(0)));
    BOOST_CHECK(std::isnan(topology.getFictitiousQ0(0)));
    BOOST_CHECK(!topology.hasFictitiousP0());
    BOOST_CHECK(!topology.hasFictitiousQ0());

    //Test setter/getter on the bus keep the total fictitious value 
    //We do not enforce how it is distributed among the nodes to allow different behaviors
    topology.getTerminal(0).get().getBusView().getBus().get().setFictitiousP0(3.0);
    topology.getTerminal(0).get().getBusView().getBus().get().setFictitiousQ0(4.0);
    BOOST_CHECK_CLOSE(3.0, topology.getTerminal(0).get().getBusView().getBus().get().getFictitiousP0(), std::numeric_limits<double>::epsilon());
    BOOST_CHECK_CLOSE(4.0, topology.getTerminal(0).get().getBusView().getBus().get().getFictitiousQ0(), std::numeric_limits<double>::epsilon());
    BOOST_CHECK(topology.hasFictitiousP0());
    BOOST_CHECK(topology.hasFictitiousQ0());
}

BOOST_AUTO_TEST_CASE(Validation) {
    Network network = createNetworkTest1();

    BOOST_CHECK_EQUAL(ValidationLevel::STEADY_STATE_HYPOTHESIS, network.getMinimumValidationLevel());
    BOOST_CHECK_EQUAL(ValidationLevel::STEADY_STATE_HYPOTHESIS, network.getValidationLevel());
    BOOST_CHECK_NO_THROW(network.runValidationChecks(ValidationLevel::STEADY_STATE_HYPOTHESIS));
    BOOST_CHECK_EQUAL(ValidationLevel::STEADY_STATE_HYPOTHESIS, network.getValidationLevel());

    POWSYBL_ASSERT_THROW(network.setMinimumAcceptableValidationLevel(ValidationLevel::UNVALID), AssertionError, "Unexpected mininimum Validation Level value: UNVALID");
    BOOST_CHECK_NO_THROW(network.setMinimumAcceptableValidationLevel(ValidationLevel::EQUIPMENT));
    BOOST_CHECK_EQUAL(ValidationLevel::EQUIPMENT, network.getMinimumValidationLevel());
    
    network.invalidateValidationLevel();

    VoltageLevel& vl = network.getVoltageLevel("voltageLevel1");
    vl.newLoad()
        .setId("unchecked")
        .setP0(1.0)
        .setQ0(1.0)
        .setNode(3)
        .add();
    BOOST_CHECK_EQUAL(ValidationLevel::STEADY_STATE_HYPOTHESIS, network.getValidationLevel());
    BOOST_CHECK_NO_THROW(network.runValidationChecks(ValidationLevel::STEADY_STATE_HYPOTHESIS));
    BOOST_CHECK_EQUAL(ValidationLevel::STEADY_STATE_HYPOTHESIS, network.getValidationLevel());

    Load& load = vl.newLoad()
        .setId("unchecked2")
        .setNode(10)
        .add();
    BOOST_CHECK_EQUAL(ValidationLevel::EQUIPMENT, network.getValidationLevel());
    POWSYBL_ASSERT_THROW(network.setMinimumAcceptableValidationLevel(ValidationLevel::STEADY_STATE_HYPOTHESIS), ValidationException, "Network 'network': Network should be corrected in order to correspond to validation level STEADY_STATE_HYPOTHESIS");

    load.setP0(0.0).setQ0(0.0);
    BOOST_CHECK_EQUAL(ValidationLevel::STEADY_STATE_HYPOTHESIS, network.getValidationLevel());

    BOOST_CHECK_NO_THROW(network.setMinimumAcceptableValidationLevel(ValidationLevel::STEADY_STATE_HYPOTHESIS));

}

BOOST_AUTO_TEST_CASE(ScadaNetwork) {
    Network network = powsybl::network::ScadaNetworkFactory::create();

    BOOST_CHECK_EQUAL(ValidationLevel::EQUIPMENT, network.getValidationLevel());
    BOOST_CHECK_NO_THROW(network.runValidationChecks(ValidationLevel::EQUIPMENT));
    BOOST_CHECK_EQUAL(ValidationLevel::EQUIPMENT, network.getValidationLevel());

    POWSYBL_ASSERT_THROW(network.runValidationChecks(ValidationLevel::STEADY_STATE_HYPOTHESIS), ValidationException, "Battery 'battery': p0 is invalid");

    POWSYBL_ASSERT_THROW(network.setMinimumAcceptableValidationLevel(ValidationLevel::STEADY_STATE_HYPOTHESIS), ValidationException, "Network 'scada': Network should be corrected in order to correspond to validation level STEADY_STATE_HYPOTHESIS");

}

BOOST_AUTO_TEST_CASE(permanentLimitValidationLevelTest) {
    Network network = powsybl::network::EurostagFactory::createWithFixedLimits();

    BOOST_CHECK_EQUAL(ValidationLevel::STEADY_STATE_HYPOTHESIS, network.getMinimumValidationLevel());
    BOOST_CHECK_EQUAL(ValidationLevel::STEADY_STATE_HYPOTHESIS, network.getValidationLevel());
    BOOST_CHECK_NO_THROW(network.runValidationChecks(ValidationLevel::STEADY_STATE_HYPOTHESIS));
    ActivePowerLimits& limits = network.getLine("NHV1_NHV2_1").getActivePowerLimits2().get();
    POWSYBL_ASSERT_THROW(limits.setPermanentLimit(stdcxx::nan()), ValidationException, "AC line 'NHV1_NHV2_1': permanent limit must be defined if temporary limits are present");

    network.setMinimumAcceptableValidationLevel(ValidationLevel::EQUIPMENT);
    limits.setPermanentLimit(stdcxx::nan());
    BOOST_CHECK(std::isnan(limits.getPermanentLimit()));
    BOOST_CHECK_EQUAL(ValidationLevel::EQUIPMENT, network.getValidationLevel());
}

BOOST_AUTO_TEST_CASE(permanentLimitAdderValidationLevelTest) {
    Network network = powsybl::network::EurostagFactory::createWithFixedLimits();

    BOOST_CHECK_EQUAL(ValidationLevel::STEADY_STATE_HYPOTHESIS, network.getMinimumValidationLevel());
    BOOST_CHECK_EQUAL(ValidationLevel::STEADY_STATE_HYPOTHESIS, network.getValidationLevel());

    OperationalLimitsGroup& unselectedGroup = network.getLine("NHV1_NHV2_1").newOperationalLimitsGroup1("unselectedGroup");
    CurrentLimitsAdder adder = unselectedGroup.newCurrentLimits();
    adder.setPermanentLimit(stdcxx::nan())
                .beginTemporaryLimit()
                .setName("5'")
                .setAcceptableDuration(300)
                .setValue(1000)
                .endTemporaryLimit();
    POWSYBL_ASSERT_THROW(adder.add(), ValidationException, "AC line 'NHV1_NHV2_1': permanent limit must be defined if temporary limits are present");

    network.setMinimumAcceptableValidationLevel(ValidationLevel::EQUIPMENT);
    adder.add();
    BOOST_CHECK_EQUAL(ValidationLevel::EQUIPMENT, network.getValidationLevel());
}

BOOST_AUTO_TEST_CASE(equipmentAndSSHStatesActionOnErrorValidationTest) {

    logging::LoggerFactory::getInstance().addLogger("powsybl::iidm", stdcxx::make_unique<logging::ContainerLogger>());
    logging::ContainerLogger& logger = dynamic_cast<logging::ContainerLogger&>(logging::LoggerFactory::getLogger("powsybl::iidm"));
    BOOST_CHECK_EQUAL(0, logger.size());

    Network network("oneLoad", "test");
    network.setMinimumAcceptableValidationLevel(ValidationLevel::EQUIPMENT);

    //Check SILENT option, as minimum ValidationLevel is set to EQUIPMENT, nothing is reported during creation:
    Substation& s1 = network.newSubstation()
                .setId("S1")
                .setCountry(Country::FR)
                .setTso("RTE")
                .setGeographicalTags({"A"})
                .add();
    VoltageLevel& vl1 = s1.newVoltageLevel()
                .setId("VL1")
                .setNominalV(24.0)
                .setTopologyKind(TopologyKind::BUS_BREAKER)
                .add();
    Bus& loadBus = vl1.getBusBreakerView().newBus()
                .setId("LoadBus")
                .add();
    vl1.newLoad()
                .setId("LOAD")
                .setBus(loadBus.getId())
                .setConnectableBus(loadBus.getId())
                .add();

    BOOST_CHECK_EQUAL(ValidationLevel::EQUIPMENT, network.getValidationLevel());
    BOOST_CHECK_EQUAL(0, logger.size());

    //RunValidationChecks does output log 
    network.runValidationChecks(ValidationLevel::EQUIPMENT);

    BOOST_CHECK_EQUAL(2, logger.size());
    BOOST_CHECK_EQUAL("Load 'LOAD':  p0 is invalid", logger.getLogMessage(0).getMessage());
    BOOST_CHECK_EQUAL("Load 'LOAD':  q0 is invalid", logger.getLogMessage(1).getMessage());

    POWSYBL_ASSERT_THROW(network.setMinimumAcceptableValidationLevel(ValidationLevel::STEADY_STATE_HYPOTHESIS), ValidationException, "Network 'oneLoad': Network should be corrected in order to correspond to validation level STEADY_STATE_HYPOTHESIS");

    //Define steady-state attributes:
    network.getLoad("LOAD").setP0(10.0).setQ0(-5.0);
    //no additional logged warning : 
    BOOST_CHECK_EQUAL(2, logger.size());

    //Running ValidationChecks without warnings:
    BOOST_CHECK_EQUAL(ValidationLevel::STEADY_STATE_HYPOTHESIS, network.runValidationChecks(ValidationLevel::EQUIPMENT));
    BOOST_CHECK_EQUAL(ValidationLevel::STEADY_STATE_HYPOTHESIS, network.getValidationLevel());
    BOOST_CHECK_EQUAL(2, logger.size());

}

BOOST_AUTO_TEST_SUITE_END()

}  // namespace iidm

}  // namespace powsybl
