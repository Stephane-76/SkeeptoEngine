//==============================================================================
// TestSkVariantArray
// Flat tVariant arrays on cell attributes, including [x] indexing.
//==============================================================================
#ifndef TestSkVariantArray_hpp
#define TestSkVariantArray_hpp

#include <cppunit/extensions/HelperMacros.h>

#include <SkApplication.hpp>
#include <SkApi.hpp>

using namespace SkRoot;
using namespace SkSpreadSheet;

class TestSkVariantArray : public CPPUNIT_NS::TestFixture {
	CPPUNIT_TEST_SUITE(TestSkVariantArray);
	CPPUNIT_TEST(TestRejectManualEntry);
	CPPUNIT_TEST(TestStoreAndCopy);
	CPPUNIT_TEST(TestFormulaOperators);
	CPPUNIT_TEST(TestSumIndexRows);
	CPPUNIT_TEST(TestAttributeArray);
	CPPUNIT_TEST(TestJsonAndUndo);
	CPPUNIT_TEST(TestParserIndex);
	CPPUNIT_TEST(TestKeyLookup);
	CPPUNIT_TEST_SUITE_END();
private:
	tApplication* m_Application;
	tApi* m_Api;
	tVariant MakeIntGrid();
	tVariant MakeStringList();
	tVariant MakeDimensionTable();
	void EnsureFactClass(tString sRef);
public:
	TestSkVariantArray();
private:
	void TestRejectManualEntry();
	void TestStoreAndCopy();
	void TestFormulaOperators();
	void TestSumIndexRows();
	void TestAttributeArray();
	void TestJsonAndUndo();
	void TestParserIndex();
	void TestKeyLookup();
public:
	void setUp();
	void tearDown();
};

#endif
