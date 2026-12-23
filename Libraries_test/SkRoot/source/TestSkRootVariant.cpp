//==============================================================================
// TestSkRoot
// Test library SkRootVariant
//==============================================================================

#include "../include/TestSkRootVariant.hpp"
#include <rapidjson/document.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>
#include <type_traits>
#include <utility>

// Registers the fixture into the 'registry'
CPPUNIT_TEST_SUITE_REGISTRATION(TestSkRootVariant);

// We can send it to the API of a feature 
TestSkRootVariant::TestSkRootVariant():CPPUNIT_NS::TestFixture(), m_Application(nullptr) {
	m_Application = nullptr;
};

void TestSkRootVariant::TestVariant() {
	tString wTitle = "Test variant";
	tString wSubTitle = "integer";
	//tInt wPhase = 1;
	tVariant wV1 = 1;
	tVariant wV2 = 2;

	tVariant wV3;
	//cout << endl;
	//cout << wPhase++ << endl;
	wV3 = wV1/ 0; CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, ((wV3.Type() == tVariantType::t_error) && (wV3.Error().Code() == tTypeError::t_div0)));
	//cout << wPhase++ << endl;
	wV3= wV1 + wV2; CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, ((wV3.Type()==tVariantType::t_int) && (wV3.Int()==3)));
	//cout << wPhase++ << endl;
	wV3 = wV1 - wV2; CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, ((wV3.Type() == tVariantType::t_int) && (wV3.Int() == -1)));
	{
		tVariant wHi = INT_MAX;
		tVariant wOne = 1;
		tVariant wSum = wHi + wOne;
		CPPUNIT_ASSERT_MESSAGE(wTitle + " int add overflow widens to double",
			wSum.IsDouble() && wSum.Double() == static_cast<tDouble>(INT_MAX) + 1.0);
		tVariant wLo = INT_MIN;
		tVariant wDiff = wLo - wOne;
		CPPUNIT_ASSERT_MESSAGE(wTitle + " int sub overflow widens to double",
			wDiff.IsDouble() && wDiff.Double() == static_cast<tDouble>(INT_MIN) - 1.0);
	}
	//cout << wPhase++ << endl;

	wV1 = 1233.34;
	wV3 = wV2 - wV1; CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, ((wV3.Type() == tVariantType::t_double) && (wV3.Double() == -1231.34)));
	//cout << wPhase++ << endl;
	wV3 = wV2 / 0; CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, ((wV3.Type() == tVariantType::t_error) && (wV3.Error().Code() == tTypeError::t_div0)));

	// String
	wSubTitle = "string";

	tVariant wS1 = "Hello";
	tVariant wS3 = wS1 + wV1; 	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, ((wS3.Type() == tVariantType::t_error) && (wS3.Error().Code() == tTypeError::t_value)));
	wS3 = wS1 + " Word"; CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, wS3.String() == "Hello Word");

	tVariant wS2 = " Word";
	wS3 = wS1 + wS2; CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, wS3.String() == "Hello Word");
    
    wSubTitle= "Test 50 > 40";
    tVariant wVariant1=40;
    tVariant wVariant2=50.5;
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, wVariant2>wVariant1);
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, !(wVariant1>wVariant2));
    
    wSubTitle= "Test 50 < 40";
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, (wVariant1<wVariant2));
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, !(wVariant2<wVariant1));
    
    wSubTitle= "Test 50 => 40";
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, wVariant2>=wVariant1);
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, !(wVariant1>=wVariant2));
    
    wSubTitle= "Test 50 <= 40";
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, (wVariant1<=wVariant2));
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, !(wVariant2<=wVariant1));
 
    wVariant2=40;
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, !(wVariant2>wVariant1));
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, !(wVariant1>wVariant2));
    
    wSubTitle= "Test 40 < 40";
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, !(wVariant1<wVariant2));
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, !(wVariant2<wVariant1));
    
    wSubTitle= "Test 40 => 40";
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, wVariant2>=wVariant1);
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, (wVariant1>=wVariant2));
    
    wSubTitle= "Test 40 <= 40";
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, (wVariant1<=wVariant2));
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, (wVariant2<=wVariant1));
    
}

void TestSkRootVariant::TestVariantClass() {
	tString wTitle = "Test class variant";
	tString wSubTitle = "integer + SkVariant TestClass";

	tRootVariant wVariantClass(10, "cm");
	tVariant wI1 = 1;

	tVariant wResult = wI1 + &wVariantClass;

	tRootVariant* wResultClass = dynamic_cast<tRootVariant*>(wResult.Class());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, wResultClass != nullptr);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle+" value ", wResultClass->Value()->Int()==11);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", wResultClass->GetUnit() == "cm");
	
	tRootVariant wClass1(20, "cm");
	tRootVariant wClass2(10, "cm");
	tVariant wVariantClass1 = &wClass1;
	tVariant wVariantClass2 = &wClass2;
    
    // Multiply
    wSubTitle = "Multiply  TestClass";
	wResult = wVariantClass1 * wVariantClass2;

	wResultClass = dynamic_cast<tRootVariant*>(wResult.Class());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle, wResultClass != nullptr);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", wResultClass->Value()->Int() == 200);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", wResultClass->GetUnit() == "cm");

    // Divide
    wSubTitle = "Divide  TestClass";
    wResult = wVariantClass1 / wVariantClass2;
    wResultClass = dynamic_cast<tRootVariant*>(wResult.Class());
    
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", wResultClass->Value()->Double() == 20);
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", wResultClass->GetUnit() == "cm");
}

void TestSkRootVariant::TestParse() {
    // US
    tApplication::Instance()->Locale("us");
    tString wTitle = "Test variant parse";
	tVariant wVariant;
    
	tString wStringValue = "Hello ///\\sqdsqdsqdqs";
	wVariant.Parse(wStringValue);
	tString wSubTitle = "Parse " + wStringValue;
	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", wVariant.String() == wStringValue);

	wVariant.Parse("12345");
	wSubTitle = "Parse 12345";
	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", wVariant.Int() == 12345);

	wVariant.Parse("12345.67");
	wSubTitle = "Parse 12345.67";
	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", round(wVariant.Double() * 100.0) / 100.0 == 12345.67);
    
    tApplication::Instance()->Locale("fr");
    wVariant.Parse("12345,67");
    wSubTitle = "Parse 12345,67 fr";
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", round(wVariant.Double() * 100.0) / 100.0 == 12345.67);
    
	tApplication::Instance()->Locale("us");
	wVariant.Parse("10-01-2023");
	wSubTitle = "Parse 10/01/2023";
	//cout << endl << wVariant.Str() << endl;
	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", wVariant.Str() == "10-01-2023");

	wVariant.Parse("01-02-2023");
	wSubTitle = "Parse 2023/02/01";
	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", wVariant.Str() == "01-02-2023");


	wVariant.Parse("9-1-2023");
	wSubTitle = "Parse 1/9/2023";
	//cout << endl << wVariant.Str() << endl;
	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", wVariant.Str() == "09-01-2023");

	wVariant.Parse("12-30-2023");
	wSubTitle = "Parse 2023/2/1";
	CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", wVariant.Str() == "12-30-2023");
	
    tApplication::Instance()->Locale("fr");
    wVariant.Parse("01/02/2023");
    wSubTitle = "Parse 01/02/2023";
    //cout << endl << wVariant.Str() << endl;
    
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", wVariant.Str() == "02-01-2023");

    wVariant.Parse("28/02/2023");
    wSubTitle = "Parse 28/02/2023";
    //cout << endl << wVariant.Str() << endl;
    
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", wVariant.Str() == "02-28-2023");

    // Boolean value
    wSubTitle = "Parse boolean true false";
    wVariant.Parse("true");
    //cout << endl << wVariant.Str() << endl;
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ",( (wVariant.Bool() == true) && (wVariant.Type()==tVariantType::t_bool)) );
    wVariant.Parse("false");
    //cout << endl << wVariant.Str() << endl;
    CPPUNIT_ASSERT_MESSAGE(wTitle + " " + wSubTitle + " value ", ((wVariant.Bool() == false) && (wVariant.Type()==tVariantType::t_bool)) );

}


// =============================================================================
// Excel "&" concatenation operator
// Regression test for the bug where ="LABEL ("&Year-1&")" returned #VALUE!
// because Ampersand was routed through tVariant::operator+, which is strict
// on types. Ampersand must coerce every non-error operand to text.
// =============================================================================
void TestSkRootVariant::TestAmpersand() {
	tString wTitle = "Test Ampersand";
	// Force a stable locale: t_double formatting depends on Locale->Decimal()
	// (the FR locale would output "1,5" instead of "1.5").
	tApplication::Instance()->Locale("us");

	// string & string -------------------------------------------------------
	{
		tVariant wA = tString("Hello ");
		tVariant wB = tString("World");
		tVariant wR = Ampersand(wA, wB);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " string&string type",
			wR.Type() == tVariantType::t_string);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " string&string value",
			wR.String() == "Hello World");
	}

	// string & int — the bug from the user report --------------------------
	// ="ANNÉE DERNIÈRE ("&Year-1&")"  <=> ("LABEL (" & 2024) & ")"
	{
		tVariant wLabel = tString("LABEL (");
		tVariant wYear = tInt(2024);
		tVariant wClose = tString(")");
		tVariant wMid = Ampersand(wLabel, wYear);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " string&int type",
			wMid.Type() == tVariantType::t_string);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " string&int value",
			wMid.String() == "LABEL (2024");
		tVariant wFull = Ampersand(wMid, wClose);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " full chain value",
			wFull.String() == "LABEL (2024)");
	}

	// int & string (symmetric) ---------------------------------------------
	{
		tVariant wYear = tInt(2024);
		tVariant wSuffix = tString(" results");
		tVariant wR = Ampersand(wYear, wSuffix);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " int&string value",
			wR.String() == "2024 results");
	}

	// string & double (locale US) ------------------------------------------
	{
		tVariant wA = tString("x=");
		tVariant wB = tDouble(1.5);
		tVariant wR = Ampersand(wA, wB);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " string&double type",
			wR.Type() == tVariantType::t_string);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " string&double value (us)",
			wR.String() == "x=1.5");
	}

	// string & double (locale FR) — verifies decimal-separator localization
	{
		tApplication::Instance()->Locale("fr");
		tVariant wA = tString("x=");
		tVariant wB = tDouble(1.5);
		tVariant wR = Ampersand(wA, wB);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " string&double value (fr)",
			wR.String() == "x=1,5");
		tApplication::Instance()->Locale("us");
	}

	// string & bool (Excel renders TRUE/FALSE in uppercase) -----------------
	{
		tVariant wA = tString("flag=");
		tVariant wT = tBool(true);
		tVariant wF = tBool(false);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " string&bool true",
			Ampersand(wA, wT).String() == "flag=TRUE");
		CPPUNIT_ASSERT_MESSAGE(wTitle + " string&bool false",
			Ampersand(wA, wF).String() == "flag=FALSE");
	}

	// null treated as empty string -----------------------------------------
	{
		tVariant wA = tString("X");
		tVariant wNull;
		CPPUNIT_ASSERT_MESSAGE(wTitle + " null right",
			Ampersand(wA, wNull).String() == "X");
		CPPUNIT_ASSERT_MESSAGE(wTitle + " null left",
			Ampersand(wNull, wA).String() == "X");
		CPPUNIT_ASSERT_MESSAGE(wTitle + " null & null",
			Ampersand(wNull, wNull).String() == "");
	}

	// int & int — both coerced to text (Excel: ="1"&"2" -> "12") -----------
	{
		tVariant wA = tInt(12);
		tVariant wB = tInt(34);
		tVariant wR = Ampersand(wA, wB);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " int&int type",
			wR.Type() == tVariantType::t_string);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " int&int value",
			wR.String() == "1234");
	}

	// Large whole numbers: no scientific notation (INSIDE VLOOKUP keys like #G:20701000).
	{
		tVariant wPrefix = tString("#R:BA_AH#G:");
		tVariant wAccount = tDouble(20701000.0);
		tVariant wPart1 = Ampersand(wPrefix, wAccount);
		tVariant wPart2 = Ampersand(wPart1, tString("#E:"));
		tVariant wSuffix = tDouble(225.0);
		tVariant wKeyFull = Ampersand(wPart2, wSuffix);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " VLOOKUP key large account",
			wKeyFull.String() == "#R:BA_AH#G:20701000#E:225");
	}

	// Error propagates (left and right) ------------------------------------
	{
		tVariant wErr;
		wErr.SetError(tClassError(tTypeError::t_value, ""));
		tVariant wOk = tString("ok");
		tVariant wR1 = Ampersand(wErr, wOk);
		tVariant wR2 = Ampersand(wOk, wErr);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " error left propagates",
			wR1.Type() == tVariantType::t_error);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " error right propagates",
			wR2.Type() == tVariantType::t_error);
	}

	// "+" must remain strict — regression guard for ="abc"+1 ----------------
	{
		tVariant wA = tString("abc");
		tVariant wB = tInt(1);
		tVariant wR = wA + wB;
		CPPUNIT_ASSERT_MESSAGE(wTitle + " operator+ stays strict",
			(wR.Type() == tVariantType::t_error) &&
			(wR.Error().Code() == tTypeError::t_value));
	}
}

void TestSkRootVariant::TestVariantArray() {
	tString wTitle = "Test variant array";

	// The array pointer must not widen the variant payload: the union stays 8 bytes on every target.
	// The whole variant also holds the tClass base, whose size depends on the build (debug bookkeeping,
	// pointer width): 24 bytes in the native test build, less in a wasm32 release. Only the bound is portable.
	CPPUNIT_ASSERT_MESSAGE(wTitle + " union stays 8 bytes", sizeof(tVariant_Union) == 8);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " sizeof tVariant at most 24", sizeof(tVariant) <= 24);

	tVariant wArray;
	wArray.SetArray(2, 2);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " type", wArray.IsArray());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " rows", wArray.Array()->Rows() == 2);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " cols", wArray.Array()->Cols() == 2);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " count", wArray.Array()->Count() == 4);

	wArray.Array()->Set(0, 0, tVariant(1));
	wArray.Array()->Set(0, 1, tVariant(2));
	wArray.Array()->Set(1, 0, tVariant(3));
	wArray.Array()->Set(1, 1, tVariant(4));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " at 1,1", wArray.Array()->At(1, 1).Int() == 4);

	tVariant wCopy = wArray;
	CPPUNIT_ASSERT_MESSAGE(wTitle + " copy equals", wCopy == wArray);
	wCopy.Array()->Set(0, 0, tVariant(99));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " deep copy", wArray.Array()->At(0, 0).Int() == 1);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " copy mutated", wCopy.Array()->At(0, 0).Int() == 99);

	tVariant wPlus = wArray + tVariant(10);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " plus scalar is array", wPlus.IsArray());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " plus scalar 0,0", wPlus.Array()->At(0, 0).Int() == 11);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " plus scalar 1,1", wPlus.Array()->At(1, 1).Int() == 14);

	tVariant wMinus = wArray - tVariant(1);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " minus scalar", wMinus.Array()->At(0, 1).Int() == 1);

	tVariant wTimes = wArray * tVariant(2);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " times scalar", wTimes.Array()->At(1, 0).Int() == 6);

	tVariant wDiv = wArray / tVariant(2);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " divide scalar", wDiv.Array()->At(1, 1).Double() == 2.0);

	tVariant wPeer;
	wPeer.SetArray(2, 2);
	wPeer.Array()->Set(0, 0, tVariant(10));
	wPeer.Array()->Set(0, 1, tVariant(20));
	wPeer.Array()->Set(1, 0, tVariant(30));
	wPeer.Array()->Set(1, 1, tVariant(40));
	tVariant wAdd = wArray + wPeer;
	CPPUNIT_ASSERT_MESSAGE(wTitle + " array+array", wAdd.Array()->At(1, 0).Int() == 33);

	tVariant wRow;
	wRow.SetArray(1, 2);
	wRow.Array()->Set(0, 0, tVariant(100));
	wRow.Array()->Set(0, 1, tVariant(200));
	tVariant wBroadcast = wArray + wRow;
	CPPUNIT_ASSERT_MESSAGE(wTitle + " broadcast row 0,0", wBroadcast.Array()->At(0, 0).Int() == 101);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " broadcast row 1,1", wBroadcast.Array()->At(1, 1).Int() == 204);

	// 2x2 + 3x1: the columns broadcast, the rows do not. The result keeps the larger extent (3x2)
	// and the row the 2x2 operand does not cover is #N/A (Excel).
	tVariant wTall;
	wTall.SetArray(3, 1);
	wTall.Array()->Set(0, 0, tVariant(10));
	wTall.Array()->Set(1, 0, tVariant(20));
	wTall.Array()->Set(2, 0, tVariant(30));
	tVariant wMismatch = wArray + wTall;
	CPPUNIT_ASSERT_MESSAGE(wTitle + " size mismatch is array", wMismatch.IsArray() && (wMismatch.Array() != nullptr));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " size mismatch shape",
		(wMismatch.Array()->Rows() == 3) && (wMismatch.Array()->Cols() == 2));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " size mismatch 0,0", wMismatch.Array()->At(0, 0).Int() == 11);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " size mismatch 1,1", wMismatch.Array()->At(1, 1).Int() == 24);
	for (tIndex wCol = 0; wCol < 2; ++wCol) {
		const tVariant& wOutside = wMismatch.Array()->At(2, wCol);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " size mismatch row 2 #N/A",
			wOutside.IsError() && (wOutside.Error().Code() == tTypeError::t_na));
	}

	tVariant wNeg = wArray * tVariant(-1);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " unary via * -1", wNeg.Array()->At(0, 0).Int() == -1);

	tVariant wCat = Ampersand(wArray, tVariant(tString("x")));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " ampersand", wCat.IsArray() && (wCat.Array()->At(0, 0).String() == "1x"));

	StringBuffer wBuffer;
	Writer<StringBuffer> wWriter(wBuffer);
	wWriter.StartObject();
	wArray.Json(&wWriter);
	wWriter.EndObject();

	Document wDoc;
	wDoc.Parse(wBuffer.GetString());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " json parse", !wDoc.HasParseError());
	tVariant wLoaded;
	wLoaded.Json(wDoc);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " json roundtrip type", wLoaded.IsArray());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " json roundtrip value", wLoaded.Array()->At(1, 0).Int() == 3);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " json roundtrip equal", wLoaded == wArray);

	tVariant wList;
	wList.SetArray(2, 1);
	wList.Array()->Set(0, 0, tVariant(tString("alpha")));
	wList.Array()->Set(1, 0, tVariant(tString("beta")));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " string members",
		wList.Array()->At(0, 0).String() == "alpha");

	// Out of range: read-only At() yields null, Set() is ignored, mutable At() throws.
	const tVariantArray* wConstArray = wArray.Array();
	CPPUNIT_ASSERT_MESSAGE(wTitle + " const at out of range", wConstArray->At(5, 5).IsNull());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " const at negative", wConstArray->At(-1, 0).IsNull());
	wArray.Array()->Set(5, 5, tVariant(7));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " set out of range ignored", wConstArray->At(5, 5).IsNull());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " set out of range keeps cells", wConstArray->At(1, 1).Int() == 4);
	CPPUNIT_ASSERT_THROW_MESSAGE(wTitle + " mutable at out of range",
		wArray.Array()->At(5, 5), tExceptionInternalError);

	// Negative shape collapses to an empty array.
	tVariantArray wEmpty(-1, 3);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " negative shape", (wEmpty.Rows() == 0) && (wEmpty.Cols() == 0));

	// Copy assignment is deep; move construction and assignment take the storage and leave 0x0.
	tVariantArray wSource(2, 3);
	wSource.Set(1, 2, tVariant(tString("corner")));
	tVariantArray wAssigned;
	wAssigned = wSource;
	wAssigned.Set(0, 0, tVariant(5));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " copy assign shape", (wAssigned.Rows() == 2) && (wAssigned.Cols() == 3));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " copy assign value", wAssigned.At(1, 2).String() == "corner");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " copy assign is deep", wSource.At(0, 0).IsNull());
	tVariantArray wMoved(std::move(wSource));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move ctor shape", (wMoved.Rows() == 2) && (wMoved.Cols() == 3));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move ctor value", wMoved.At(1, 2).String() == "corner");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move ctor source empty", (wSource.Rows() == 0) && (wSource.Count() == 0));
	tVariantArray wMoveAssigned(1, 1);
	wMoveAssigned = std::move(wMoved);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move assign value", wMoveAssigned.At(1, 2).String() == "corner");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move assign source empty", (wMoved.Rows() == 0) && (wMoved.Count() == 0));

	// Assigning a variant from a cell of its own array must not read freed memory.
	tVariant wAlias;
	wAlias.SetArray(1, 2);
	wAlias.Array()->Set(0, 0, tVariant(tString("first")));
	wAlias.Array()->Set(0, 1, tVariant(tString("second")));
	wAlias = wConstArray->At(1, 0);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " assign from other array cell", wAlias.IsInt() && (wAlias.Int() == 3));
	wAlias.SetArray(1, 2);
	wAlias.Array()->Set(0, 0, tVariant(tString("first")));
	wAlias.Array()->Set(0, 1, tVariant(tString("second")));
	wAlias = wAlias.Array()->At(0, 1);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " assign from own cell", wAlias.IsString() && (wAlias.String() == "second"));

	// Self-assignment keeps the value.
	tVariant& wSelf = wAlias;
	wAlias = wSelf;
	CPPUNIT_ASSERT_MESSAGE(wTitle + " self assignment", wAlias.IsString() && (wAlias.String() == "second"));

	// Nested arrays are not allowed: Set() stores #VALUE!, and SetArray flattens a nested cell.
	tVariant wNested;
	wNested.SetArray(1, 1);
	wNested.Array()->Set(0, 0, tVariant(1));
	tVariant wOuter;
	wOuter.SetArray(1, 2);
	wOuter.Array()->Set(0, 0, tVariant(5));
	wOuter.Array()->Set(0, 1, wNested);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " set nested is #VALUE!",
		wOuter.Array()->At(0, 1).IsError() && (wOuter.Array()->At(0, 1).Error().Code() == tTypeError::t_value));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " set nested keeps sibling", wOuter.Array()->At(0, 0).Int() == 5);
	wOuter.Array()->At(0, 1) = wNested;
	tVariant wFlat;
	wFlat.SetArray(*wOuter.Array());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " publish nested is #VALUE!",
		wFlat.IsArray() && wFlat.Array()->At(0, 1).IsError()
		&& (wFlat.Array()->At(0, 1).Error().Code() == tTypeError::t_value));

	const tChar* wNestedJson =
		"{\"t\":\"a\",\"v\":{\"r\":1,\"c\":1,\"v\":[{\"t\":\"a\",\"v\":{\"r\":1,\"c\":1,\"v\":[{\"t\":\"i\",\"v\":1}]}}]}}";
	Document wNestedDoc;
	wNestedDoc.Parse(wNestedJson);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " nested json parse", !wNestedDoc.HasParseError());
	tVariant wNestedLoaded;
	wNestedLoaded.Json(wNestedDoc);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " nested json is #VALUE!",
		wNestedLoaded.IsArray() && wNestedLoaded.Array()->At(0, 0).IsError()
		&& (wNestedLoaded.Array()->At(0, 0).Error().Code() == tTypeError::t_value));

	// JSON whose declared shape does not match the stored cells loads as an empty array.
	const tChar* wBadShapes[] = {
		"{\"t\":\"a\",\"v\":{\"r\":2000000000,\"c\":2000000000,\"v\":[{\"t\":\"i\",\"v\":1}]}}",
		"{\"t\":\"a\",\"v\":{\"r\":2,\"c\":2,\"v\":[{\"t\":\"i\",\"v\":1}]}}",
		"{\"t\":\"a\",\"v\":{\"r\":1,\"c\":1,\"v\":[{\"t\":\"i\",\"v\":1},{\"t\":\"i\",\"v\":2}]}}"
	};
	for (const tChar* wBadShape : wBadShapes) {
		Document wBadDoc;
		wBadDoc.Parse(wBadShape);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " bad shape parse", !wBadDoc.HasParseError());
		tVariant wBadLoaded;
		wBadLoaded.Json(wBadDoc);
		CPPUNIT_ASSERT_MESSAGE(wTitle + " bad shape is empty array",
			wBadLoaded.IsArray() && (wBadLoaded.Array()->Count() == 0));
	}

	// Broadcasting of one dimension: the result takes the larger size.
	CPPUNIT_ASSERT_MESSAGE(wTitle + " broadcast equal", tVariantArray::BroadcastSize(3, 3) == 3);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " broadcast left 1", tVariantArray::BroadcastSize(1, 4) == 4);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " broadcast right 1", tVariantArray::BroadcastSize(5, 1) == 5);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " broadcast larger right", tVariantArray::BroadcastSize(2, 3) == 3);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " broadcast larger left", tVariantArray::BroadcastSize(3, 2) == 3);
	// An operand of size 1 covers every index of the result, any other size only its own extent.
	CPPUNIT_ASSERT_MESSAGE(wTitle + " covers index single", tVariantArray::BroadcastCoversIndex(1, 7));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " covers index inside", tVariantArray::BroadcastCoversIndex(3, 2));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " covers index outside", !tVariantArray::BroadcastCoversIndex(3, 3));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " covers index negative", !tVariantArray::BroadcastCoversIndex(3, -1));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " covers index empty", !tVariantArray::BroadcastCoversIndex(0, 0));

	// Folding shapes: column 3x1 with row 1x2 gives 3x2; a 2x1 column keeps it (its third row is
	// simply not covered); an empty array has no shape.
	tVariantArray wColumn(3, 1);
	tVariantArray wLine(1, 2);
	tVariantArray wOther(2, 1);
	wColumn.Set(0, 0, tVariant(10));
	wColumn.Set(1, 0, tVariant(20));
	wColumn.Set(2, 0, tVariant(30));
	wLine.Set(0, 0, tVariant(1));
	wLine.Set(0, 1, tVariant(2));
	tIndex wShapeRows = 1;
	tIndex wShapeCols = 1;
	CPPUNIT_ASSERT_MESSAGE(wTitle + " shape column", wColumn.BroadcastShape(wShapeRows, wShapeCols));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " shape column result", (wShapeRows == 3) && (wShapeCols == 1));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " shape line", wLine.BroadcastShape(wShapeRows, wShapeCols));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " shape line result", (wShapeRows == 3) && (wShapeCols == 2));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " shape shorter column", wOther.BroadcastShape(wShapeRows, wShapeCols));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " shape shorter column result", (wShapeRows == 3) && (wShapeCols == 2));
	tVariantArray wNoCell;
	CPPUNIT_ASSERT_MESSAGE(wTitle + " shape empty", !wNoCell.BroadcastShape(wShapeRows, wShapeCols));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " shape empty keeps shape", (wShapeRows == 3) && (wShapeCols == 2));
	// A larger operand folded after a smaller one extends the shape.
	tIndex wGrowRows = 1;
	tIndex wGrowCols = 1;
	CPPUNIT_ASSERT_MESSAGE(wTitle + " shape grow first", wOther.BroadcastShape(wGrowRows, wGrowCols));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " shape grow second", wColumn.BroadcastShape(wGrowRows, wGrowCols));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " shape grow result", (wGrowRows == 3) && (wGrowCols == 1));

	// Broadcasting read: the single column / row is reused for every index of the 3x2 result.
	CPPUNIT_ASSERT_MESSAGE(wTitle + " broadcast column", wColumn.AtBroadcast(2, 1).Int() == 30);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " broadcast line", wLine.AtBroadcast(2, 1).Int() == 2);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " broadcast keeps real index", wColumn.AtBroadcast(1, 0).Int() == 20);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " broadcast out of range", wColumn.AtBroadcast(3, 0).IsNull());
	tVariantArray wSingle(1, 1);
	wSingle.Set(0, 0, tVariant(7));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " broadcast 1x1", wSingle.AtBroadcast(5, 9).Int() == 7);

	// Which cells of the 3x2 result each operand covers.
	CPPUNIT_ASSERT_MESSAGE(wTitle + " covers column last row", wColumn.BroadcastCovers(2, 1));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " covers line last row", wLine.BroadcastCovers(2, 1));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " covers line outside cols", !wLine.BroadcastCovers(0, 2));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " covers shorter column inside", wOther.BroadcastCovers(1, 1));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " covers shorter column outside", !wOther.BroadcastCovers(2, 0));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " covers 1x1", wSingle.BroadcastCovers(5, 9));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " covers empty", !wNoCell.BroadcastCovers(0, 0));

	// Operators on array variants: 3x1 + 2x1 keeps 3 rows, the row the shorter operand lacks is #N/A.
	wOther.Set(0, 0, tVariant(1));
	wOther.Set(1, 0, tVariant(2));
	tVariant wSum = tVariant(wColumn) + tVariant(wOther);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " sum mismatch is array", wSum.IsArray() && (wSum.Array() != nullptr));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " sum mismatch shape", (wSum.Array()->Rows() == 3) && (wSum.Array()->Cols() == 1));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " sum mismatch row 0", wSum.Array()->At(0, 0).Int() == 11);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " sum mismatch row 1", wSum.Array()->At(1, 0).Int() == 22);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " sum mismatch row 2 #N/A",
		wSum.Array()->At(2, 0).IsError() && (wSum.Array()->At(2, 0).Error().Code() == tTypeError::t_na));
	// Shorter operand first, and a 3x1 column against the 1x2 row still broadcasts to 3x2.
	tVariant wDiff = tVariant(wOther) - tVariant(wColumn);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " diff mismatch shape", wDiff.IsArray() && (wDiff.Array()->Rows() == 3));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " diff mismatch row 1", wDiff.Array()->At(1, 0).Int() == -18);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " diff mismatch row 2 #N/A",
		wDiff.Array()->At(2, 0).IsError() && (wDiff.Array()->At(2, 0).Error().Code() == tTypeError::t_na));
	tVariant wGrid = tVariant(wColumn) * tVariant(wLine);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " grid shape",
		wGrid.IsArray() && (wGrid.Array()->Rows() == 3) && (wGrid.Array()->Cols() == 2));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " grid corner", wGrid.Array()->At(2, 1).Int() == 60);
	// An empty array operand has no result.
	tVariant wNoResult = tVariant(wColumn) + tVariant(wNoCell);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " empty operand",
		wNoResult.IsError() && (wNoResult.Error().Code() == tTypeError::t_value));
}

void TestSkRootVariant::TestVariantMove() {
	tString wTitle = "Test variant move";

	// Assignment returns a reference to the assigned variant, not a copy of it.
	tVariant wTarget;
	tVariant wSource(tString("text"));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " copy assign returns a reference",
		std::is_lvalue_reference<decltype(wTarget = wSource)>::value);
	const tVariant& wReturned = (wTarget = wSource);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " copy assign returns itself", &wReturned == &wTarget);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " copy assign value", wTarget.String() == "text");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " copy assign keeps source", wSource.String() == "text");

	// A vector of variants may only move its cells when it grows if the move cannot throw.
	CPPUNIT_ASSERT_MESSAGE(wTitle + " nothrow move constructible",
		std::is_nothrow_move_constructible<tVariant>::value);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " nothrow move assignable",
		std::is_nothrow_move_assignable<tVariant>::value);

	// Move construction of an array variant: the array object itself changes owner, the source is null.
	tVariant wArray;
	wArray.SetArray(2, 2);
	wArray.Array()->Set(0, 0, tVariant(1));
	wArray.Array()->Set(1, 1, tVariant(tString("corner")));
	wArray.Extra(7);
	tVariantArray* wStorage = wArray.Array();
	tVariant wMoved(std::move(wArray));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move ctor is array", wMoved.IsArray());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move ctor takes the array", wMoved.Array() == wStorage);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move ctor value", wMoved.Array()->At(1, 1).String() == "corner");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move ctor keeps extra", wMoved.Extra() == 7);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move ctor source is null", wArray.IsNull());

	// Move assignment: the previous payload of the target is released, the source is null.
	tVariant wAssigned(tString("old"));
	wAssigned = std::move(wMoved);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move assign takes the array", wAssigned.IsArray() && (wAssigned.Array() == wStorage));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move assign keeps extra", wAssigned.Extra() == 7);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move assign source is null", wMoved.IsNull());
	const tVariant& wMoveReturned = (wTarget = std::move(wSource));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move assign returns itself", &wMoveReturned == &wTarget);

	// Self move assignment keeps the value.
	tVariant& wSelf = wAssigned;
	wAssigned = std::move(wSelf);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " self move assign", wAssigned.IsArray() && (wAssigned.Array() == wStorage));

	// Moving from a cell of its own array must not read freed memory.
	tVariant wAlias;
	wAlias.SetArray(1, 2);
	wAlias.Array()->Set(0, 0, tVariant(tString("first")));
	wAlias.Array()->Set(0, 1, tVariant(tString("second")));
	wAlias = std::move(wAlias.Array()->At(0, 1));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move assign from own cell", wAlias.IsString() && (wAlias.String() == "second"));

	// The other payload types: string, error, class; a scalar is simply carried over.
	tVariant wText(tString("hello"));
	tVariant wTextMoved(std::move(wText));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move string", wTextMoved.IsString() && (wTextMoved.String() == "hello"));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move string source is null", wText.IsNull());
	tVariant wError(tClassError(tTypeError::t_na, "missing"));
	tVariant wErrorMoved;
	wErrorMoved = std::move(wError);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move error",
		wErrorMoved.IsError() && (wErrorMoved.Error().Code() == tTypeError::t_na));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move error source is null", wError.IsNull());
	tRootVariant wUnitClass(20, "cm");
	tVariant wClassVariant = &wUnitClass;
	tVirtualClass* wClassStorage = wClassVariant.Class();
	tVariant wClassMoved(std::move(wClassVariant));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move class", wClassMoved.IsClass() && (wClassMoved.Class() == wClassStorage));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move class source is null", wClassVariant.IsNull());
	tVariant wNumber(42);
	tVariant wNumberMoved(std::move(wNumber));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move int", wNumberMoved.IsInt() && (wNumberMoved.Int() == 42));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " move int source is null", wNumber.IsNull());
	// A temporary is moved, not copied.
	wTarget = tVariant(tString("temporary"));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " assign temporary", wTarget.String() == "temporary");

	// SetArray / constructor from a movable array: the cells are taken, not copied, and the source is 0x0.
	tVariantArray wLocal(2, 3);
	wLocal.Set(1, 2, tVariant(tString("cell")));
	const tVariant* wCells = &wLocal.At(0, 0);
	tVariant wHolder(tString("before"));
	wHolder.SetArray(std::move(wLocal));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " set array move shape",
		wHolder.IsArray() && (wHolder.Array()->Rows() == 2) && (wHolder.Array()->Cols() == 3));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " set array move takes the cells", &wHolder.Array()->At(0, 0) == wCells);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " set array move value", wHolder.Array()->At(1, 2).String() == "cell");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " set array move source empty", (wLocal.Rows() == 0) && (wLocal.Count() == 0));
	tVariantArray wOther(1, 2);
	wOther.Set(0, 1, tVariant(9));
	const tVariant* wOtherCells = &wOther.At(0, 0);
	tVariant wBuilt(std::move(wOther));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " ctor array move takes the cells",
		wBuilt.IsArray() && (&wBuilt.Array()->At(0, 0) == wOtherCells));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " ctor array move value", wBuilt.Array()->At(0, 1).Int() == 9);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " ctor array move source empty", wOther.Count() == 0);

	// Setting a variant from the array it already owns keeps the content (copy and move forms).
	wHolder.SetArray(*wHolder.Array());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " set own array copy",
		wHolder.IsArray() && (wHolder.Array()->Count() == 6) && (wHolder.Array()->At(1, 2).String() == "cell"));
	wHolder.SetArray(std::move(*wHolder.Array()));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " set own array move",
		wHolder.IsArray() && (wHolder.Array()->Count() == 6) && (wHolder.Array()->At(1, 2).String() == "cell"));

#ifdef _DEBUGLeak
	// Cost of each operation, counted in tClass objects constructed (debug allocation index):
	// a 10x10 array is 1 tVariantArray + 100 tVariant cells.
	auto wConstructedBetween = [](tClass& sBefore, tClass& sAfter) -> tInt {
		return(sAfter.GetNbAlloc() - sBefore.GetNbAlloc() - 1);
	};
	tVariant wBig;
	wBig.SetArray(10, 10);
	tVariant wBigTarget;
	{
		tClass wBefore;
		wBigTarget = wBig;
		tClass wAfter;
		CPPUNIT_ASSERT_MESSAGE(wTitle + " copy assign makes one copy", wConstructedBetween(wBefore, wAfter) == 101);
	}
	{
		tClass wBefore;
		wBigTarget = std::move(wBig);
		tClass wAfter;
		CPPUNIT_ASSERT_MESSAGE(wTitle + " move assign constructs nothing", wConstructedBetween(wBefore, wAfter) == 0);
	}
	{
		tClass wBefore;
		tVariant wBigBuilt(std::move(wBigTarget));
		tClass wAfter;
		CPPUNIT_ASSERT_MESSAGE(wTitle + " move ctor constructs the variant only", wConstructedBetween(wBefore, wAfter) == 1);
	}
	{
		tVariantArray wGrid(10, 10);
		tVariant wGridHolder;
		tClass wBefore;
		wGridHolder.SetArray(std::move(wGrid));
		tClass wAfter;
		CPPUNIT_ASSERT_MESSAGE(wTitle + " set array move constructs the array object only",
			wConstructedBetween(wBefore, wAfter) == 1);
	}
#endif
}

void TestSkRootVariant::setUp() {
	m_Application = tApplication::Instance();
};

void TestSkRootVariant::tearDown() {

}

void TestSkRootVariant::Error(tString sMessage) {
	//CPPUNIT_ASSERT_THROW_MESSAGE("Error " + sMessage, false, tException);
};

void TestSkRootVariant::Warning(tString sMessage) {
	CPPUNIT_ASSERT_MESSAGE("Warning " + sMessage, false);
};
