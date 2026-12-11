/**
 * Copyright (c) 2019, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <sstream>

#include <boost/test/unit_test.hpp>

#include <powsybl/stdcxx/math.hpp>
#include <powsybl/xml/XmlStreamException.hpp>
#include <powsybl/xml/XmlStreamWriter.hpp>

#include <powsybl/test/AssertionUtils.hpp>

namespace powsybl {

namespace xml {

BOOST_AUTO_TEST_SUITE(XmlWriterTestSuite)

BOOST_AUTO_TEST_CASE(XmlWriteApiWriteElementAttribute) {

    std::stringstream ss;
    powsybl::xml::XmlStreamWriter writer(ss, false);

    writer.writeStartDocument("UTF-8", "1.0");

    writer.writeStartElement("ns", "element");

    writer.setPrefix("ns", "http://ns/1_0");
    writer.setPrefix("ns2", "http://ns2/1_0");

    writer.writeAttribute("elementAttr", "elementAttrValue");
    writer.writeAttribute("elementAttr2", 1);
    writer.writeAttribute("elementAttr3", 1.0);
    writer.writeOptionalAttribute("elementAttr4", 1.0); // should be written
    writer.writeOptionalAttribute("elementAttr5", stdcxx::nan()); // should not be written
    writer.writeOptionalAttribute("elementAttr6", "a", "");
    writer.writeOptionalAttribute("elementAttr7", 1.0, 0.0); // should be written
    writer.writeOptionalAttribute("elementAttr8", 1.0, 1.0); // should not be written
    writer.writeOptionalAttribute("elementAttr9", stdcxx::nan(), 1.0); // should not be written

    // add a sub-element
    writer.writeStartElement("", "subElement");
    writer.writeAttribute("subElementAttr", "subElementAttrValue");
    writer.writeEndElement();

    writer.writeEndElement();

    writer.writeEndDocument();

    std::string result = ss.str();

    BOOST_CHECK(result.find("<?xml version=\"1.0\" encoding=\"UTF-8\"?>") != std::string::npos);
    BOOST_CHECK(result.find(
        "<ns:element xmlns:ns=\"http://ns/1_0\" xmlns:ns2=\"http://ns2/1_0\" elementAttr=\"elementAttrValue\" "
        "elementAttr2=\"1\" elementAttr3=\"1\" elementAttr4=\"1\" elementAttr6=\"a\" elementAttr7=\"1\">"
        "<subElement subElementAttr=\"subElementAttrValue\"/>"
        "</ns:element>") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(FailureEncoding) {

    std::stringstream ss;
    powsybl::xml::XmlStreamWriter writer(ss, false);

    POWSYBL_ASSERT_THROW(writer.writeStartDocument("aaa", "-1.0"), powsybl::xml::XmlStreamException,
                         "Unable to get encoder for encoding aaa");
}

BOOST_AUTO_TEST_CASE(FailureStartElementFails) {

    std::stringstream ss;
    powsybl::xml::XmlStreamWriter writer(ss, false);

    writer.writeStartDocument("UTF-8", "1.0");

    POWSYBL_ASSERT_THROW(writer.writeStartElement("", ""), powsybl::xml::XmlStreamException,
                         "Failed to write start element ");
}

BOOST_AUTO_TEST_CASE(FailureStartElement) {

    std::stringstream ss;
    powsybl::xml::XmlStreamWriter writer(ss, false);

    writer.writeStartDocument("UTF-8", "1.0");
    writer.writeStartElement("", "network");

    POWSYBL_ASSERT_THROW(writer.writeAttribute("", ""), powsybl::xml::XmlStreamException,
                         "Failed to write attribute ");
}

BOOST_AUTO_TEST_CASE(FailureSetPrefix) {

    std::stringstream ss;
    powsybl::xml::XmlStreamWriter writer(ss, false);

    writer.writeStartDocument("UTF-8", "1.0");
    writer.writeStartElement("", "network");

    POWSYBL_ASSERT_THROW(writer.setPrefix("", ""), powsybl::xml::XmlStreamException, "Prefix cannot be empty");
}

BOOST_AUTO_TEST_CASE(writeListAttributeCSVFormated) {

    std::stringstream ss;
    powsybl::xml::XmlStreamWriter writer(ss, false);

    writer.writeStartDocument("UTF-8", "1.0");
    writer.writeStartElement("", "element");

    writer.writeArrayAttribute("testListFormated0", std::list<std::string>{"\"", "\"\"", "\"\"\"", ",", ",\",", " ","A"});
    writer.writeArrayAttribute("testListFormated1", std::list<std::string>{"test\"Value"});
    writer.writeArrayAttribute("testListFormated2", std::list<std::string>{"\"testValue"});
    writer.writeArrayAttribute("testListFormated3", std::list<std::string>{"testValue\""});
    writer.writeArrayAttribute("testListFormated4", std::list<std::string>{"test,Value,,,,"});

    //Set will use the same formating but will be sorted
    writer.writeArrayAttribute("testSetFormated0", std::set<std::string>{"\"", "\"\"", "\"\"\"", ",", ",\",", " ","A"});
    writer.writeArrayAttribute("testSetFormated1", std::set<std::string>{"test\"Value"});
    writer.writeArrayAttribute("testSetFormated2", std::set<std::string>{"\"testValue"});
    writer.writeArrayAttribute("testSetFormated3", std::set<std::string>{"testValue\""});
    writer.writeArrayAttribute("testSetFormated4", std::set<std::string>{"test,Value,,,,"});

    writer.writeEndElement();
    writer.writeEndDocument();

    std::string result = ss.str();

    BOOST_CHECK(result.find("testListFormated0=\"&quot;&quot;&quot;&quot;,&quot;&quot;&quot;&quot;&quot;&quot;,&quot;&quot;&quot;&quot;&quot;&quot;&quot;&quot;,&quot;,&quot;,&quot;,&quot;&quot;,&quot;, ,A\"") != std::string::npos);
    BOOST_CHECK(result.find("testListFormated1=\"&quot;test&quot;&quot;Value&quot;\"") != std::string::npos);
    BOOST_CHECK(result.find("testListFormated2=\"&quot;&quot;&quot;testValue&quot;\"") != std::string::npos);
    BOOST_CHECK(result.find("testListFormated3=\"&quot;testValue&quot;&quot;&quot;\"") != std::string::npos);
    BOOST_CHECK(result.find("testListFormated4=\"&quot;test,Value,,,,&quot;\"") != std::string::npos);

    BOOST_CHECK(result.find("testSetFormated0=\" ,&quot;&quot;&quot;&quot;,&quot;&quot;&quot;&quot;&quot;&quot;,&quot;&quot;&quot;&quot;&quot;&quot;&quot;&quot;,&quot;,&quot;,&quot;,&quot;&quot;,&quot;,A\"") != std::string::npos);
    BOOST_CHECK(result.find("testSetFormated1=\"&quot;test&quot;&quot;Value&quot;\"") != std::string::npos);
    BOOST_CHECK(result.find("testSetFormated2=\"&quot;&quot;&quot;testValue&quot;\"") != std::string::npos);
    BOOST_CHECK(result.find("testSetFormated3=\"&quot;testValue&quot;&quot;&quot;\"") != std::string::npos);
    BOOST_CHECK(result.find("testSetFormated4=\"&quot;test,Value,,,,&quot;\"") != std::string::npos);
}

BOOST_AUTO_TEST_SUITE_END()

}  // namespace xml

}  // namespace powsybl
