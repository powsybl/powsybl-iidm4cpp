/**
 * Copyright (c) 2019, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <boost/test/unit_test.hpp>

#include <boost/algorithm/string/join.hpp>

#include <powsybl/PowsyblException.hpp>
#include <powsybl/iidm/ActivePowerLimitsAdder.hpp>
#include <powsybl/iidm/ApparentPowerLimitsAdder.hpp>
#include <powsybl/iidm/BatteryAdder.hpp>
#include <powsybl/iidm/BoundaryLine.hpp>
#include <powsybl/iidm/BoundaryLineAdder.hpp>
#include <powsybl/iidm/BoundaryLineGeneration.hpp>
#include <powsybl/iidm/CurrentLimitsAdder.hpp>
#include <powsybl/iidm/Generator.hpp>
#include <powsybl/iidm/GeneratorAdder.hpp>
#include <powsybl/iidm/HvdcLine.hpp>
#include <powsybl/iidm/HvdcLineAdder.hpp>
#include <powsybl/iidm/LccConverterStation.hpp>
#include <powsybl/iidm/LccConverterStationAdder.hpp>
#include <powsybl/iidm/Line.hpp>
#include <powsybl/iidm/LineAdder.hpp>
#include <powsybl/iidm/Load.hpp>
#include <powsybl/iidm/LoadAdder.hpp>
#include <powsybl/iidm/LoadZipModel.hpp>
#include <powsybl/iidm/Network.hpp>
#include <powsybl/iidm/PhaseTapChangerAdder.hpp>
#include <powsybl/iidm/RatioTapChangerAdder.hpp>
#include <powsybl/iidm/ShuntCompensatorAdder.hpp>
#include <powsybl/iidm/StaticVarCompensatorAdder.hpp>
#include <powsybl/iidm/Substation.hpp>
#include <powsybl/iidm/ThreeWindingsTransformer.hpp>
#include <powsybl/iidm/ThreeWindingsTransformerAdder.hpp>
#include <powsybl/iidm/TieLine.hpp>
#include <powsybl/iidm/TieLineAdder.hpp>
#include <powsybl/iidm/TwoWindingsTransformer.hpp>
#include <powsybl/iidm/TwoWindingsTransformerAdder.hpp>
#include <powsybl/iidm/VoltageLevel.hpp>
#include <powsybl/iidm/VscConverterStation.hpp>
#include <powsybl/iidm/VscConverterStationAdder.hpp>
#include <powsybl/iidm/converter/ExportOptions.hpp>
#include <powsybl/iidm/converter/FakeAnonymizer.hpp>
#include <powsybl/iidm/converter/ImportOptions.hpp>
#include <powsybl/iidm/converter/xml/IidmXmlVersion.hpp>
#include <powsybl/network/EurostagFactory.hpp>
#include <powsybl/network/LoadBarExt.hpp>
#include <powsybl/network/LoadFooExt.hpp>
#include <powsybl/network/MultipleExtensionsTestNetworkFactory.hpp>
#include <powsybl/network/ScadaNetworkFactory.hpp>
#include <powsybl/stdcxx/Properties.hpp>
#include <powsybl/test/AssertionUtils.hpp>
#include <powsybl/test/ResourceFixture.hpp>
#include <powsybl/test/converter/RoundTrip.hpp>

#include "extensions/NetworkSourceExt.hpp"
#include "extensions/TerminalMockExt.hpp"

namespace powsybl {

namespace iidm {

namespace converter {

namespace xml {

BOOST_AUTO_TEST_SUITE(NetworkXmlTest)

void assertNetwork(const Network& network) {
    BOOST_CHECK_EQUAL("terminalRef", network.getId());
    BOOST_CHECK_EQUAL("2000-11-08T19:00:00+01:00", network.getCaseDate().toString());
    BOOST_CHECK_EQUAL(0, network.getForecastDistance());
    BOOST_CHECK_EQUAL("test", network.getSourceFormat());

}

Network& createSubnetwork(Network& rootnetwork, int num) {
    std::string blId = "dl" + std::to_string(num);
    std::string voltageLevelId = "vl" + std::to_string(num);
    std::string busId = "b" + std::to_string(num);

    Network& network = rootnetwork.newSubnetwork("Network-" + std::to_string(num), "format");
    Substation& s1 = network.newSubstation()
                        .setId("s" + std::to_string(num))
                        .setCountry(Country::FR)
                        .add();
    VoltageLevel& vl1 = s1.newVoltageLevel()
                           .setId(voltageLevelId)
                           .setNominalV(380)
                           .setTopologyKind(TopologyKind::BUS_BREAKER)
                           .add();
    vl1.getBusBreakerView().newBus().setId(busId).add();
    network.getVoltageLevel(voltageLevelId).newBoundaryLine().setId(blId).setName(blId + "_name").setConnectableBus(busId).setBus(busId).setP0(0.0).setQ0(0.0).setR(1.0).setX(2.0).setG(4.0).setB(5.0).setPairingKey("code").add();

    // Add an extension on the network and on an inner element
    network.addExtension(stdcxx::make_unique<extensions::NetworkSourceExt>(network, "Source_" + std::to_string(num)));

    if (num == 1) {
        Generator& generator = vl1.newGenerator()
                                  .setId("GEN")
                                  .setBus(busId)
                                  .setConnectableBus(busId)
                                  .setMinP(-9999.99)
                                  .setMaxP(9999.99)
                                  .setVoltageRegulatorOn(true)
                                  .setTargetV(24.5)
                                  .setTargetP(607.0)
                                  .setTargetQ(301.0)
                                  .add();
        generator.newMinMaxReactiveLimits()
            .setMinQ(-9999.99)
            .setMaxQ(9999.99)
            .add();
    } else if (num == 2) {
        vl1.newLoad()
            .setId("LOAD")
            .setBus(busId)
            .setConnectableBus(busId)
            .setP0(600.0)
            .setQ0(200.0)
            .add();

        // Add an extension on an inner element
        Load& load = network.getLoad("LOAD");
        load.addExtension(stdcxx::make_unique<extensions::TerminalMockExt>(load));
    }
    return network;
}

BOOST_AUTO_TEST_CASE(StartByComments) {

    const std::string& networkStr = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                                    "<!-- test --> "
                                    "<iidm:network xmlns:iidm=\"http://www.itesla_project.eu/schema/iidm/1_0\" "
                                    "              id=\"terminalRef\" "
                                    "              caseDate=\"2000-11-08T19:00:00.000+01:00\" "
                                    "              forecastDistance=\"0\" "
                                    "              sourceFormat=\"test\">"
                                    "    <!-- test comment --> "
                                    "</iidm:network>";

    std::istringstream stream(networkStr);
    const Network& network = Network::readXml("network.xiidm", stream);
    assertNetwork(network);
}

BOOST_AUTO_TEST_CASE(Basic) {

    const std::string& networkStr = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                                    "<iidm:network xmlns:iidm=\"http://www.itesla_project.eu/schema/iidm/1_0\" "
                                    "              id=\"terminalRef\" "
                                    "              caseDate=\"2000-11-08T19:00:00.000+01:00\" "
                                    "              forecastDistance=\"0\" "
                                    "              sourceFormat=\"test\">"
                                    "</iidm:network>";

    std::istringstream stream(networkStr);
    const Network& network = Network::readXml("network.xiidm", stream);
    assertNetwork(network);
}

BOOST_AUTO_TEST_CASE(NoPrefix) {

    const std::string& networkStr = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                                    "<network xmlns=\"http://www.itesla_project.eu/schema/iidm/1_0\" "
                                    "              id=\"terminalRef\" "
                                    "              caseDate=\"2000-11-08T19:00:00.000+01:00\" "
                                    "              forecastDistance=\"0\" "
                                    "              sourceFormat=\"test\">"
                                    "</network>";

    std::istringstream stream(networkStr);
    const Network& network = Network::readXml("network.xiidm", stream);
    assertNetwork(network);
}

BOOST_AUTO_TEST_CASE(SpecialChars) {

    const std::string& networkStr = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                                    "<network xmlns:iidm=\"http://www.itesla_project.eu/schema/iidm/1_0\" "
                                    "              id=\"ø/Ø - ö/Ö - æ/Æ - ä/Ä - å/Å (aa/Aa)\" "
                                    "              caseDate=\"2014-11-08T19:00:00.000+01:00\" "
                                    "              forecastDistance=\"0\" "
                                    "              sourceFormat=\"test\">"
                                    "</network>";

    std::istringstream stream(networkStr);
    const Network& network = Network::readXml("network.xiidm", stream);
    BOOST_CHECK_EQUAL("ø/Ø - ö/Ö - æ/Æ - ä/Ä - å/Å (aa/Aa)", network.getId());
}

BOOST_AUTO_TEST_CASE(FromParameters) {

    const std::string& networkStr = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                                    "<network xmlns:iidm=\"http://www.itesla_project.eu/schema/iidm/1_0\" "
                                    "              id=\"ø/Ø - ö/Ö - æ/Æ - ä/Ä - å/Å (aa/Aa)\" "
                                    "              caseDate=\"2014-11-08T19:00:00.000+01:00\" "
                                    "              forecastDistance=\"0\" "
                                    "              sourceFormat=\"test\">"
                                    "</network>";
    std::stringstream stream;
    stream << networkStr;

    stdcxx::Properties properties;
    properties.set(ImportOptions::THROW_EXCEPTION_IF_EXTENSION_NOT_FOUND, "true");

    const Network& network = Network::readXml("network.xiidm", stream, ImportOptions(properties));

    std::stringstream ostream;
    const std::string& filename = stdcxx::format("%1%.xiidm", network.getId());
    Network::writeXml(filename, ostream, network, ExportOptions(properties));

    properties.set(ExportOptions::TOPOLOGY_LEVEL, "true");
    POWSYBL_ASSERT_THROW(Network::writeXml(filename, ostream, network, ExportOptions(properties)), AssertionError, "Unexpected TopologyLevel name: true");
    properties.remove(ExportOptions::TOPOLOGY_LEVEL);

    std::set<std::string> extensions;
    extensions.insert("extension1");
    extensions.insert("extension2");
    properties.set(ExportOptions::EXTENSIONS_INCLUDED_LIST, boost::algorithm::join(extensions, ","));
    Network::writeXml(filename, ostream, network, ExportOptions(properties));
}

BOOST_AUTO_TEST_CASE(WriteFromParametersCheckExtensions) {
    Network network = powsybl::network::MultipleExtensionsTestNetworkFactory::MultipleExtensionsTestNetworkFactory::create();

    stdcxx::Properties properties;
    std::stringstream ostream;
    const std::string& filename = stdcxx::format("%1%.xiidm", network.getId());

    properties.set(ExportOptions::EXTENSIONS_INCLUDED_LIST, "loadBar");
    Network::writeXml(filename, ostream, network, ExportOptions(properties));
    const std::string& loadBarOnly = ostream.str();
    BOOST_TEST(loadBarOnly.find("loadBar") != std::string::npos);
    BOOST_TEST(loadBarOnly.find("loadFoo") == std::string::npos);

    ostream.str("");
    ostream.clear();
    properties.set(ExportOptions::EXTENSIONS_INCLUDED_LIST, "loadFoo");
    Network::writeXml(filename, ostream, network, ExportOptions(properties));
    const std::string& loadFooOnly = ostream.str();
    BOOST_TEST(loadFooOnly.find("loadBar") == std::string::npos);
    BOOST_TEST(loadFooOnly.find("loadFoo") != std::string::npos);

    ostream.str("");
    ostream.clear();
    properties.remove(ExportOptions::EXTENSIONS_INCLUDED_LIST);
    Network::writeXml(filename, ostream, network, ExportOptions(properties));
    const std::string& loadAllExtsOutput = ostream.str();
    BOOST_TEST(loadAllExtsOutput.find("loadBar") != std::string::npos);
    BOOST_TEST(loadAllExtsOutput.find("loadFoo") != std::string::npos);

    ostream.str("");
    ostream.clear();
    properties.set(ExportOptions::EXTENSIONS_EXCLUDED_LIST, "");
    Network::writeXml(filename, ostream, network, ExportOptions(properties));
    const std::string& loadAllExtsOutput2 = ostream.str();
    BOOST_TEST(loadAllExtsOutput2.find("loadBar") != std::string::npos);
    BOOST_TEST(loadAllExtsOutput2.find("loadFoo") != std::string::npos);

    std::stringstream referenceStream;
    Network::writeXml(filename, referenceStream, network);
    const std::string& refOutput = referenceStream.str();
    BOOST_TEST(refOutput.find("loadBar") != std::string::npos);
    BOOST_TEST(refOutput.find("loadFoo") != std::string::npos);

    BOOST_CHECK_EQUAL(refOutput, loadAllExtsOutput);
}

BOOST_AUTO_TEST_CASE(ReadFromParametersCheckExtensions) {
    stdcxx::Properties properties;
    std::stringstream inputStream;

    Network network = powsybl::network::MultipleExtensionsTestNetworkFactory::MultipleExtensionsTestNetworkFactory::create();
    const std::string& filename = stdcxx::format("%1%.xiidm", network.getId());
    Network::writeXml(filename, inputStream, network);

    std::string refString = inputStream.str();

    properties.set(ImportOptions::EXTENSIONS_INCLUDED_LIST, "loadFoo");
    inputStream.str(refString);
    inputStream.clear();
    Network fooNetwork = Network::readXml(filename, inputStream, ImportOptions(properties));
    BOOST_CHECK_EQUAL(1UL, boost::size(fooNetwork.getLoad("LOAD").getExtensions()));
    BOOST_CHECK_EQUAL(1UL, boost::size(fooNetwork.getLoad("LOAD2").getExtensions()));

    properties.set(ImportOptions::EXTENSIONS_INCLUDED_LIST, "loadBar");
    inputStream.str(refString);
    inputStream.clear();
    Network barNetwork = Network::readXml(filename, inputStream, ImportOptions(properties));
    BOOST_CHECK_EQUAL(1UL, boost::size(barNetwork.getLoad("LOAD").getExtensions()));
    BOOST_CHECK_EQUAL(0UL, boost::size(barNetwork.getLoad("LOAD2").getExtensions()));

    properties.remove(ImportOptions::EXTENSIONS_INCLUDED_LIST);
    inputStream.str(refString);
    inputStream.clear();
    Network allExtNetwork = Network::readXml(filename, inputStream, ImportOptions(properties));
    BOOST_CHECK_EQUAL(2UL, boost::size(allExtNetwork.getLoad("LOAD").getExtensions()));
    BOOST_CHECK_EQUAL(1UL, boost::size(allExtNetwork.getLoad("LOAD2").getExtensions()));

    properties.set(ImportOptions::EXTENSIONS_EXCLUDED_LIST, "");
    inputStream.str(refString);
    inputStream.clear();
    Network allExtNetwork2 = Network::readXml(filename, inputStream, ImportOptions(properties));
    BOOST_CHECK_EQUAL(2UL, boost::size(allExtNetwork.getLoad("LOAD").getExtensions()));
    BOOST_CHECK_EQUAL(1UL, boost::size(allExtNetwork.getLoad("LOAD2").getExtensions()));
}

BOOST_FIXTURE_TEST_CASE(testScada, test::ResourceFixture) {

    Network network = powsybl::network::ScadaNetworkFactory::create();
    BOOST_CHECK_EQUAL(ValidationLevel::EQUIPMENT, network.getMinimumValidationLevel());
    BOOST_CHECK_EQUAL(ValidationLevel::EQUIPMENT, network.runValidationChecks(ValidationLevel::EQUIPMENT));

    const auto& scadaRefXmlPath = test::converter::RoundTrip::getVersionedNetworkPath("scadaNetwork.xml",IidmXmlVersion::CURRENT_IIDM_XML_VERSION());
    Network networkRef = Network::readXml(scadaRefXmlPath);
    BOOST_CHECK_EQUAL(ValidationLevel::EQUIPMENT, networkRef.getMinimumValidationLevel());
    BOOST_CHECK_EQUAL(ValidationLevel::EQUIPMENT, networkRef.runValidationChecks(ValidationLevel::EQUIPMENT));
    POWSYBL_ASSERT_THROW(networkRef.runValidationChecks(ValidationLevel::STEADY_STATE_HYPOTHESIS), ValidationException, "Battery 'battery': p0 is invalid");
    

    const std::string& filename = stdcxx::format("%1%.xiidm", network.getId());
    const std::string& filenameRef = stdcxx::format("%1%.xiidm", networkRef.getId());
    std::stringstream buffer;
    iidm::Network::writeXml(filename, buffer, network);
    std::stringstream bufferRef;
    iidm::Network::writeXml(filenameRef, bufferRef, networkRef);

    test::converter::RoundTrip::compareXml(bufferRef.str(), buffer.str());
    test::converter::RoundTrip::compareXml(test::converter::RoundTrip::getVersionedNetwork("scadaNetworkRoundTrip.xml",IidmXmlVersion::CURRENT_IIDM_XML_VERSION()),buffer.str());
    test::converter::RoundTrip::roundTripVersionedXmlFromMinToCurrentVersionTest("scadaNetworkRoundTrip.xml", IidmXmlVersion::V1_7());

}

BOOST_FIXTURE_TEST_CASE(subnetworksRoundTrip, test::ResourceFixture) {

    Network n0 = Network("Network-0", "format");
    n0.setCaseDate(stdcxx::DateTime::parse("2013-01-15T18:40:00+01:00"));

    // add an extension at root network level
    n0.addExtension(stdcxx::make_unique<extensions::NetworkSourceExt>(n0, "Source_0"));

    Network& n1 = createSubnetwork(n0, 1);
    Network& n2 = createSubnetwork(n0, 2);
    n1.setCaseDate(stdcxx::DateTime::parse("2013-01-15T18:41:00+01:00"));
    n2.setCaseDate(stdcxx::DateTime::parse("2013-01-15T18:42:00+01:00"));

    n0.newTieLine().setId("dl1 + dl2")
                    .setName("dl1_name + dl2_name")
                    .setBoundaryLine1("dl1")
                    .setBoundaryLine2("dl2")
                    .add();

    std::string filename = "subnetworks.xml";
    for (const auto& version : iidm::converter::xml::IidmXmlVersion::all()) {
        if(version.get() >= IidmXmlVersion::V1_5()) {
            const auto& writer = [&version, &filename](const Network& n, std::ostream& stream) {
                converter::ExportOptions options;
                options.setVersion(version.get().toString("."));
                Network::writeXml(filename, stream, n, options);
            };
            const auto& reader = [&filename](const std::string& xmlBytes) {
                std::istringstream stream(xmlBytes);
                return Network::readXml(filename, stream);
            };
            const auto& ref = test::converter::RoundTrip::getVersionedNetwork(filename, version);
            Network readNetwork = test::converter::RoundTrip::run(n0, writer, reader, test::converter::RoundTrip::compareXml, ref.c_str());
            if(version.get() >= IidmXmlVersion::V1_11()) { //from V1_11, subnetworks supported, and not flatten by default:
                BOOST_CHECK_EQUAL(2, readNetwork.getSubNetworksCount());
            } else { //before that, subnetworks were not supported:
                BOOST_CHECK_EQUAL(0, readNetwork.getSubNetworksCount());
            }
        }
    }

}

BOOST_FIXTURE_TEST_CASE(failImportSeveralSubnetworkLevels, test::ResourceFixture) {
    const auto& refXmlPath = test::converter::RoundTrip::getVersionedNetworkPath("multiple-subnetwork-levels.xml",IidmXmlVersion::CURRENT_IIDM_XML_VERSION());
    POWSYBL_ASSERT_THROW(Network::readXml(refXmlPath), PowsyblException, "Only one level of subnetwork is currently supported.");
}

BOOST_FIXTURE_TEST_CASE(skipExtensionsTest, test::ResourceFixture) {
    const auto& refXmlPath = test::converter::RoundTrip::getVersionedNetworkPath("skippedExtensions.xml",IidmXmlVersion::CURRENT_IIDM_XML_VERSION());
    Network networkReadExtensions = Network::readXml(refXmlPath);
    Load& load1 = networkReadExtensions.getLoad("LOAD");

    POWSYBL_ASSERT_REF_TRUE(load1.findExtension<powsybl::network::LoadBarExt>());
    POWSYBL_ASSERT_REF_TRUE(load1.findExtension<powsybl::network::LoadFooExt>());
    BOOST_CHECK(load1.getModelType() == LoadModelType::ZIP);

    // Read file with only terminalMockNoSerialize and loadFoo
    converter::ImportOptions importSkipOptions = ImportOptions();
    importSkipOptions.addIncludedExtension("terminalMockNoSerialize").addIncludedExtension("loadFoo");
    Network networkReadSkipExtensions = Network::readXml(refXmlPath, importSkipOptions);
    Load& load2 = networkReadSkipExtensions.getLoad("LOAD");
    POWSYBL_ASSERT_REF_FALSE(load2.findExtension<powsybl::network::LoadBarExt>());
    POWSYBL_ASSERT_REF_TRUE(load2.findExtension<powsybl::network::LoadFooExt>());
    BOOST_CHECK(load2.getModelType() == LoadModelType::ZIP);
}

BOOST_FIXTURE_TEST_CASE(emptyFormatTest, test::ResourceFixture) {
    Network network("testId", "");
    const std::string& filename = stdcxx::format("%1%.xiidm", network.getId());

    for (const auto& version : iidm::converter::xml::IidmXmlVersion::all()) {
        const auto& writer = [&version, &filename](const iidm::Network& n, std::ostream& stream) {
            iidm::converter::ExportOptions options;
            options.setVersion(version.get().toString("."));
            iidm::Network::writeXml(filename, stream, n, options);
        };

        const auto& reader = [&filename](const std::string& xmlBytes) {
            std::istringstream stream(xmlBytes);
            return iidm::Network::readXml(filename, stream);
        };

        std::stringstream buffer;
        writer(network, buffer);

        Network networkRead = reader(buffer.str());
        BOOST_CHECK_EQUAL("testId", networkRead.getId());
        BOOST_CHECK(networkRead.getSourceFormat().empty());
    }
}

BOOST_FIXTURE_TEST_CASE(exportTopologyLevelVoltageLevels, test::ResourceFixture) {

    std::string networkNodeBreakerFilename = "voltageLevelTopology/testNetworkNodeBreaker.xml";
    std::string networkWithTopologyLevelsFilename = "voltageLevelTopology/topologyLevelVoltageLevels.xml";

    Network networkNBK = Network::readXml(ResourceFixture::getResourcePath(networkNodeBreakerFilename));

    stdcxx::Properties properties;
    properties.set(ExportOptions::VOLTAGE_LEVELS_BUS_BREAKER, "vl1,vl2,vl3");
    properties.set(ExportOptions::VOLTAGE_LEVELS_BUS_BRANCH, "vl3,VL_DC_Converter"); // vl3 not unique so ignored, thus exported as NODE_BREAKER
    ExportOptions options(properties);

    const auto& writer = [&options](const iidm::Network& n, std::ostream& stream) {
        iidm::Network::writeXml(stdcxx::format("%1%.xiidm", n.getId()), stream, n, options);
    };
    test::converter::RoundTrip::writeXmlTest(networkNBK, writer, ResourceFixture::getResource(networkWithTopologyLevelsFilename));

    //AssertionError: Not implemented :
    Network networkTest = Network::readXml(ResourceFixture::getResourcePath(networkWithTopologyLevelsFilename));

    BOOST_CHECK_EQUAL(TopologyKind::NODE_BREAKER, networkNBK.getVoltageLevel("vl1").getTopologyModel().getTopologyKind());
    BOOST_CHECK_EQUAL(TopologyKind::BUS_BREAKER, networkTest.getVoltageLevel("vl1").getTopologyModel().getTopologyKind());

}

BOOST_FIXTURE_TEST_CASE(flattenExportTest, test::ResourceFixture) {
    Network n0 = Network("Network-0", "test");
    Network& n1 = createSubnetwork(n0, 1);
    Network& n2 = createSubnetwork(n0, 2);

    // add an extension and propeties at root network level and both subnetworks:
    n0.addExtension(stdcxx::make_unique<extensions::NetworkSourceExt>(n0, "Source_0"));
    n0.addAlias("n0_alias");
    n0.setProperty("n0_prop", "propVal_0");
    n1.addExtension(stdcxx::make_unique<extensions::NetworkSourceExt>(n1, "Source_1"));
    n1.addAlias("n1_alias");
    n1.setProperty("n1_prop", "propVal_1");
    n2.addExtension(stdcxx::make_unique<extensions::NetworkSourceExt>(n2, "Source_2"));
    n2.addAlias("n2_alias");
    n2.setProperty("n2_prop", "propVal_2");
    const std::string& filename = "flattenedNetwork.xiidm";

    iidm::converter::ExportOptions options;
    options.setFlatten(true);
    std::stringstream buffer;

    iidm::Network::writeXml(filename, buffer, n0, options);
    Network readNetwork = iidm::Network::readXml(filename, buffer);

    //Exported network not modified:
    BOOST_CHECK_EQUAL(2, n0.getSubNetworksCount());
    BOOST_CHECK_EQUAL(3, boost::size(n0.getIdentifiables(IdentifiableType::NETWORK)));
    //Written network is "flat":
    BOOST_CHECK_EQUAL(0, readNetwork.getSubNetworksCount());
    BOOST_CHECK_EQUAL(1, boost::size(readNetwork.getIdentifiables(IdentifiableType::NETWORK))); //only a root network

    //"subnetworks" are removed:
    BOOST_CHECK_EQUAL(boost::size(n0.getIdentifiables()) - 2, boost::size(readNetwork.getIdentifiables()));
    //Any identifiable from root can be retrieved from read Network except subnetworks:
    for (const auto& identifiableRoot : n0.getIdentifiables()) {
        std::string id = identifiableRoot.getId();
        if(id != "Network-1" && id != "Network-2") {
            readNetwork.getIdentifiable(id);
        }
    }

    //Only extensions and properties of the root network are kept
    POWSYBL_ASSERT_REF_TRUE(readNetwork.findExtension<extensions::NetworkSourceExt>());
    BOOST_CHECK_EQUAL(1, boost::size(readNetwork.getAliases()));
    BOOST_CHECK_EQUAL("n0_alias", readNetwork.getAliases().front());
    BOOST_CHECK_EQUAL(1, boost::size(readNetwork.getPropertyNames()));
    BOOST_CHECK_EQUAL("propVal_0", readNetwork.getProperty("n0_prop"));
}

BOOST_FIXTURE_TEST_CASE(flattenExportSubnetworksExtensionsAndPropertiesTest, test::ResourceFixture) {
    Network n0 = Network("Network-0", "test");
    Network& n1 = createSubnetwork(n0, 1);
    Network& n2 = createSubnetwork(n0, 2);

    // add an extension and propeties ononly on subnetworks:
    n1.addExtension(stdcxx::make_unique<extensions::NetworkSourceExt>(n1, "Source_1"));
    n1.addAlias("n1_alias");
    n1.setProperty("n1_prop", "propVal_1");
    n2.addExtension(stdcxx::make_unique<extensions::NetworkSourceExt>(n2, "Source_2"));
    n2.addAlias("n2_alias");
    n2.setProperty("n2_prop", "propVal_2");
    const std::string& filename = "flattenedNetwork.xiidm";

    iidm::converter::ExportOptions options;
    options.setFlatten(true);
    std::stringstream buffer;

    iidm::Network::writeXml(filename, buffer, n0, options);
    std::string xmlOutput = buffer.str();
    Network readNetwork = iidm::Network::readXml(filename, buffer);

    //Exported network not modified:
    BOOST_CHECK_EQUAL(2, n0.getSubNetworksCount());
    //Written network is "flat":
    BOOST_CHECK_EQUAL(0, readNetwork.getSubNetworksCount());

    //Extensions and properties on the subnetworks are not moved onto the root Network, thus are lost in the flattening export
    // though we have the extension namespace uri still declared
    BOOST_CHECK_EQUAL(0, boost::size(readNetwork.getExtensions()));
    POWSYBL_ASSERT_REF_FALSE(readNetwork.findExtension<extensions::NetworkSourceExt>());
    BOOST_CHECK_EQUAL(0, boost::size(readNetwork.getAliases()));
    BOOST_CHECK_EQUAL(0, boost::size(readNetwork.getPropertyNames()));

    //namespace is declared :
    BOOST_TEST(xmlOutput.find("xmlns:extNetworkSource=") != std::string::npos);
    //but no extension :
    BOOST_TEST(xmlOutput.find("extNetworkSource:networkSource") == std::string::npos);
    //an export of this 'readNetwork' would lose the networkSource extension namespace declaration, since there is no extension of this type anymore.

}


BOOST_FIXTURE_TEST_CASE(checkNoExportOfLowLimits, test::ResourceFixture) {

    Network lowLimitNetwork = powsybl::network::EurostagFactory::createWithMultipleSelectedFixedCurrentLimits();

    lowLimitNetwork.getLine("NHV1_NHV2_1").newOperationalLimitsGroup1("low limits")
            .newApparentPowerLimits()
            .setDetectionKind(DetectionKind::LOW)
            .beginTemporaryLimit()
            .setValue(1000)
            .setAcceptableDuration(60)
            .setName("1'")
            .endTemporaryLimit()
            .add();

    const std::string& filename = "eurostag-tutorial-multiple-selected-op-lim-group-force_low_limit.xml";


    //Export throw with default options
    std::stringstream ss;
    ExportOptions options = ExportOptions().setVersion(IidmXmlVersion::V1_17().toString("."));
    POWSYBL_ASSERT_THROW(Network::writeXml(filename, ss, lowLimitNetwork, options), PowsyblException, "The network contains low limits, export of this kind of limit is not yet supported. To force the export of the network and ignore those limits, either use the config parameter iidm.export.xml.force-export-network-with-beta-features, or ExportOptions::setForceExportNetworkWithBetaFeatures");

    const auto& writer = [&filename](const Network& n, std::ostream& stream) {
        converter::ExportOptions options;
        options.setVersion(IidmXmlVersion::V1_17().toString(".")).setForceExportNetworkWithBetaFeatures(true);
        Network::writeXml(filename, stream, n, options);
    };
    const auto& reader = [&filename](const std::string& xmlBytes) {
        std::istringstream stream(xmlBytes);
        return Network::readXml(filename, stream);
    };
    const auto& ref = test::converter::RoundTrip::getVersionedNetwork(filename, IidmXmlVersion::V1_17());
    Network importedLowLimitNetwork = test::converter::RoundTrip::run(lowLimitNetwork, writer, reader, test::converter::RoundTrip::compareXml, ref.c_str());

    POWSYBL_ASSERT_REF_TRUE(importedLowLimitNetwork.getLine("NHV1_NHV2_1").getOperationalLimitsGroup1("low limits"));
    BOOST_CHECK(importedLowLimitNetwork.getLine("NHV1_NHV2_1").getOperationalLimitsGroup1("low limits").get().isEmpty());
}

BOOST_FIXTURE_TEST_CASE(roundTripTestExportOnlyActiveGroups, test::ResourceFixture) {
    Network n = powsybl::network::EurostagFactory::createWithMultipleSelectedFixedCurrentLimits();
    TwoWindingsTransformer& twt = n.getTwoWindingsTransformer("NGEN_NHV1");
    twt.newOperationalLimitsGroup2("activated_2_1").newApparentPowerLimits().setPermanentLimit(150.0).add();
    twt.newOperationalLimitsGroup2("not_activated");
    twt.addSelectedOperationalLimitsGroups(TwoSides::TWO, {"activated_2_1"});
    n.getLine("NHV1_NHV2_1").deselectOperationalLimitsGroups(TwoSides::ONE, {"activated_1_1"});

    const std::string& filename = "eurostag-tutorial-only-active-groups.xml";
    const auto& writer = [&filename](const Network& n, std::ostream& stream) {
        converter::ExportOptions options;
        options.setVersion(IidmXmlVersion::CURRENT_IIDM_XML_VERSION().toString(".")).setOnlySelectedOperationalLimitsGroups(true);
        Network::writeXml(filename, stream, n, options);
    };
    const auto& reader = [&filename](const std::string& xmlBytes) {
        std::istringstream stream(xmlBytes);
        return Network::readXml(filename, stream);
    };

    //Export with some inactive groups, export only contains the active one
    const auto& ref = test::converter::RoundTrip::getVersionedNetwork(filename, IidmXmlVersion::CURRENT_IIDM_XML_VERSION());
    Network networkImported = test::converter::RoundTrip::run(n, writer, reader, test::converter::RoundTrip::compareXml, ref.c_str());

    //Imported network, only contains selected ones:
    auto& selectedLine1 = networkImported.getLine("NHV1_NHV2_1").getAllSelectedOperationalLimitsGroupIds(TwoSides::ONE);
    std::list<std::string> expectedSelectedLine1 = {"DEFAULT", "activated_1_2"};
    BOOST_CHECK_EQUAL(2, selectedLine1.size());
    BOOST_CHECK_EQUAL_COLLECTIONS(expectedSelectedLine1.begin(), expectedSelectedLine1.end(), selectedLine1.begin(), selectedLine1.end());
    auto allLine1 = networkImported.getLine("NHV1_NHV2_1").getOperationalLimitsGroups1();
    BOOST_CHECK_EQUAL(2, boost::size(allLine1));
    for (const auto& olgLine : allLine1) {
        BOOST_CHECK(std::find(selectedLine1.begin(), selectedLine1.end(), olgLine.getId()) != selectedLine1.end());
    }

    auto& selectedTwt2 = networkImported.getTwoWindingsTransformer("NGEN_NHV1").getAllSelectedOperationalLimitsGroupIds(TwoSides::TWO);
    BOOST_CHECK_EQUAL(1, selectedTwt2.size());
    BOOST_CHECK_EQUAL("activated_2_1", selectedTwt2.front());
    auto allTwt2 = networkImported.getTwoWindingsTransformer("NGEN_NHV1").getOperationalLimitsGroups2();
    BOOST_CHECK_EQUAL(1, boost::size(allTwt2));
    BOOST_CHECK_EQUAL("activated_2_1", allTwt2.front().getId());
}

BOOST_FIXTURE_TEST_CASE(roundTripTestExportOnlyActiveGroupsThreeWindingsTransformer, test::ResourceFixture) {
    Network n = powsybl::network::EurostagFactory::createWith3wTransformer();
    n.setCaseDate(stdcxx::DateTime::parse("2013-01-15T18:45:00.000+01:00"));
    ThreeWindingsTransformer& twt = n.getThreeWindingsTransformer("NGEN_V2_NHV1");
    twt.getLeg1().newOperationalLimitsGroup("activated_1_1").newCurrentLimits()
            .setPermanentLimit(100)
            .beginTemporaryLimit()
            .setName("40'")
            .setAcceptableDuration(40 * 60)
            .setValue(500)
            .endTemporaryLimit()
            .add();
    twt.getLeg1().newOperationalLimitsGroup("not activated").newActivePowerLimits().setPermanentLimit(10).add();
    twt.getLeg1().addSelectedOperationalLimitsGroups({"activated_1_1"});

    twt.getLeg2().newOperationalLimitsGroup("activated_2_1").newApparentPowerLimits().setPermanentLimit(75).add();
    twt.getLeg2().newOperationalLimitsGroup("activated_2_2").newApparentPowerLimits().setPermanentLimit(80).add();
    twt.getLeg2().newOperationalLimitsGroup("not activated").newApparentPowerLimits().setPermanentLimit(100).add();
    twt.getLeg2().newOperationalLimitsGroup("not activated 2").newApparentPowerLimits().setPermanentLimit(110).add();
    twt.getLeg2().addSelectedOperationalLimitsGroups({"activated_2_1", "activated_2_2"});

    twt.getLeg3().newOperationalLimitsGroup("activated_3_1").newActivePowerLimits()
            .setPermanentLimit(150)
            .beginTemporaryLimit()
            .setName("30'")
            .setAcceptableDuration(30 * 60)
            .setValue(400)
            .endTemporaryLimit()
            .add();
    twt.getLeg3().newOperationalLimitsGroup("not activated");
    twt.getLeg3().newOperationalLimitsGroup("not activated 2");
    twt.getLeg3().newOperationalLimitsGroup("not activated 3").newCurrentLimits().setPermanentLimit(500).add();
    twt.getLeg3().addSelectedOperationalLimitsGroups({"activated_3_1"});

    const std::string& filename = "eurostag-tutorial-only-active-groups-three-winding.xml";
    const auto& writer = [&filename](const Network& n, std::ostream& stream) {
        converter::ExportOptions options;
        options.setVersion(IidmXmlVersion::CURRENT_IIDM_XML_VERSION().toString(".")).setOnlySelectedOperationalLimitsGroups(true);
        Network::writeXml(filename, stream, n, options);
    };
    const auto& reader = [&filename](const std::string& xmlBytes) {
        std::istringstream stream(xmlBytes);
        return Network::readXml(filename, stream);
    };

    //Export with some inactive groups, export only contains the active one
    const auto& ref = test::converter::RoundTrip::getVersionedNetwork(filename, IidmXmlVersion::CURRENT_IIDM_XML_VERSION());
    Network networkImported = test::converter::RoundTrip::run(n, writer, reader, test::converter::RoundTrip::compareXml, ref.c_str());

    //Imported network, only contains selected ones:
    ThreeWindingsTransformer& twtImported = networkImported.getThreeWindingsTransformer("NGEN_V2_NHV1");
    BOOST_CHECK_EQUAL(1, boost::size(twtImported.getLeg1().getOperationalLimitsGroups()));
    POWSYBL_ASSERT_REF_TRUE(twtImported.getLeg1().getOperationalLimitsGroup("activated_1_1"));

    BOOST_CHECK_EQUAL(2, boost::size(twtImported.getLeg2().getOperationalLimitsGroups()));
    POWSYBL_ASSERT_REF_TRUE(twtImported.getLeg2().getOperationalLimitsGroup("activated_2_1"));
    POWSYBL_ASSERT_REF_TRUE(twtImported.getLeg2().getOperationalLimitsGroup("activated_2_2"));

    BOOST_CHECK_EQUAL(1, boost::size(twtImported.getLeg3().getOperationalLimitsGroups()));
    POWSYBL_ASSERT_REF_TRUE(twtImported.getLeg3().getOperationalLimitsGroup("activated_3_1"));
}

BOOST_FIXTURE_TEST_CASE(roundTripTestExportOnlyActiveGroupsBoundaryLine, test::ResourceFixture) {
    Network n = powsybl::network::EurostagFactory::createWithTieLinesAndAreas();
    n.setCaseDate(stdcxx::DateTime::parse("2013-01-15T18:45:00.000+01:00"));

    BoundaryLine& bl1 = n.getTieLine("NHV1_NHV2_1").getBoundaryLine1();
    BoundaryLine& bl2 = n.getTieLine("NHV1_NHV2_1").getBoundaryLine2();

    bl1.newOperationalLimitsGroup("activated_1_1").newCurrentLimits().setPermanentLimit(175).add();
    bl1.newOperationalLimitsGroup("not activated").newApparentPowerLimits().setPermanentLimit(145).add();
    bl1.addSelectedOperationalLimitsGroups({"activated_1_1"});

    bl2.newOperationalLimitsGroup("activated_1_1").newApparentPowerLimits().setPermanentLimit(135).add();
    bl2.newOperationalLimitsGroup("activated_1_2").newCurrentLimits().setPermanentLimit(500).add();
    bl2.newOperationalLimitsGroup("not activated");
    bl2.newOperationalLimitsGroup("not activated 2");
    bl2.addSelectedOperationalLimitsGroups({"activated_1_1", "activated_1_2"});


    const std::string& filename = "eurostag-tutorial-only-active-groups-boundary-line.xml";
    const auto& writer = [&filename](const Network& n, std::ostream& stream) {
        converter::ExportOptions options;
        options.setVersion(IidmXmlVersion::CURRENT_IIDM_XML_VERSION().toString(".")).setOnlySelectedOperationalLimitsGroups(true);
        Network::writeXml(filename, stream, n, options);
    };
    const auto& reader = [&filename](const std::string& xmlBytes) {
        std::istringstream stream(xmlBytes);
        return Network::readXml(filename, stream);
    };

    //Export with some inactive groups, export only contains the active one
    const auto& ref = test::converter::RoundTrip::getVersionedNetwork(filename, IidmXmlVersion::CURRENT_IIDM_XML_VERSION());
    Network networkImported = test::converter::RoundTrip::run(n, writer, reader, test::converter::RoundTrip::compareXml, ref.c_str());


    TieLine& tlImported = networkImported.getTieLine("NHV1_NHV2_1");
    BOOST_CHECK_EQUAL(1, boost::size(tlImported.getOperationalLimitsGroups1()));
    POWSYBL_ASSERT_REF_TRUE(tlImported.getOperationalLimitsGroup1("activated_1_1"));
    BOOST_CHECK_EQUAL(2, boost::size(tlImported.getOperationalLimitsGroups2()));
    POWSYBL_ASSERT_REF_TRUE(tlImported.getOperationalLimitsGroup2("activated_1_1"));
    POWSYBL_ASSERT_REF_TRUE(tlImported.getOperationalLimitsGroup2("activated_1_2"));

}


BOOST_FIXTURE_TEST_CASE(testImportOnlyActiveGroups, test::ResourceFixture) {

    const auto& refXmlPath = test::converter::RoundTrip::getVersionedNetworkPath("eurostag-tutorial-multiple-selected-op-lim-group.xml",IidmXmlVersion::CURRENT_IIDM_XML_VERSION());
    ImportOptions options;
    options.setOnlySelectedOperationalLimitsGroups(true);

    Network networkReadAllGroups = Network::readXml(refXmlPath);
    Network networkReadOnlyActiveGroups = Network::readXml(refXmlPath, options);

    //All selected group are imported
    Line& line1 = networkReadOnlyActiveGroups.getLine("NHV1_NHV2_1");
    Line& line2 = networkReadOnlyActiveGroups.getLine("NHV1_NHV2_2");

    BOOST_CHECK_EQUAL(3, line1.getAllSelectedOperationalLimitsGroupIds1().size());
    BOOST_CHECK_EQUAL(3, boost::size(line1.getOperationalLimitsGroups1()));
    for (const auto& selectedGroupId : line1.getAllSelectedOperationalLimitsGroupIds1()) {
        POWSYBL_ASSERT_REF_TRUE(line1.getOperationalLimitsGroup1(selectedGroupId));
    }
    BOOST_CHECK_EQUAL(2, line1.getAllSelectedOperationalLimitsGroupIds2().size());
    BOOST_CHECK_EQUAL(2, boost::size(line1.getOperationalLimitsGroups2()));
    for (const auto& selectedGroupId : line1.getAllSelectedOperationalLimitsGroupIds2()) {
        POWSYBL_ASSERT_REF_TRUE(line1.getOperationalLimitsGroup2(selectedGroupId));
    }

    BOOST_CHECK_EQUAL(1, line2.getAllSelectedOperationalLimitsGroupIds1().size());
    BOOST_CHECK_EQUAL(1, boost::size(line2.getOperationalLimitsGroups1()));
    for (const auto& selectedGroupId : line2.getAllSelectedOperationalLimitsGroupIds1()) {
        POWSYBL_ASSERT_REF_TRUE(line2.getOperationalLimitsGroup1(selectedGroupId));
    }
    BOOST_CHECK_EQUAL(3, line2.getAllSelectedOperationalLimitsGroupIds2().size());
    BOOST_CHECK_EQUAL(3, boost::size(line2.getOperationalLimitsGroups2()));
    for (const auto& selectedGroupId : line2.getAllSelectedOperationalLimitsGroupIds2()) {
        POWSYBL_ASSERT_REF_TRUE(line2.getOperationalLimitsGroup2(selectedGroupId));
    }

    //not selected groups are ignored:
    POWSYBL_ASSERT_REF_TRUE(networkReadAllGroups.getLine("NHV1_NHV2_1").getOperationalLimitsGroup1("not_activated"));
    POWSYBL_ASSERT_REF_TRUE(networkReadAllGroups.getLine("NHV1_NHV2_2").getOperationalLimitsGroup2("not_activated"));
    POWSYBL_ASSERT_REF_FALSE(line1.getOperationalLimitsGroup1("not_activated"));
    POWSYBL_ASSERT_REF_FALSE(line2.getOperationalLimitsGroup2("not_activated"));

}



BOOST_AUTO_TEST_SUITE_END()

}  // namespace xml

}  // namespace converter

}  // namespace iidm

}  // namespace powsybl
