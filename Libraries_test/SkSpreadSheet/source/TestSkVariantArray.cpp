//==============================================================================
// TestSkVariantArray
//==============================================================================
#include "../include/TestSkVariantArray.hpp"
#include <SkWorkBook.hpp>

TestSkVariantArray::TestSkVariantArray() : CPPUNIT_NS::TestFixture(), m_Application(nullptr), m_Api(nullptr) {
}

tVariant TestSkVariantArray::MakeIntGrid() {
	tVariant wArray;
	wArray.SetArray(2, 2);
	wArray.Array()->Set(0, 0, tVariant(1));
	wArray.Array()->Set(0, 1, tVariant(2));
	wArray.Array()->Set(1, 0, tVariant(3));
	wArray.Array()->Set(1, 1, tVariant(4));
	return(wArray);
}

tVariant TestSkVariantArray::MakeStringList() {
	tVariant wArray;
	wArray.SetArray(2, 1);
	wArray.Array()->Set(0, 0, tVariant(tString("alpha")));
	wArray.Array()->Set(1, 0, tVariant(tString("beta")));
	return(wArray);
}

tVariant TestSkVariantArray::MakeDimensionTable() {
	tVariant wArray;
	wArray.SetArray(3, 3);
	wArray.Array()->Set(0, 0, tVariant(tString("CUR")));
	wArray.Array()->Set(0, 1, tVariant(tString("EUR")));
	wArray.Array()->Set(0, 2, tVariant(false));
	wArray.Array()->Set(1, 0, tVariant(tString("REC")));
	wArray.Array()->Set(1, 1, tVariant(tString("x1")));
	wArray.Array()->Set(1, 2, tVariant(false));
	wArray.Array()->Set(2, 0, tVariant(tString("eba_dim:qOOR")));
	wArray.Array()->Set(2, 1, tVariant(tString("FR-K1")));
	wArray.Array()->Set(2, 2, tVariant(true));
	return(wArray);
}

void TestSkVariantArray::EnsureFactClass(tString sRef) {
	m_Api->UndoCellClass(sRef, "Fact");
}

void TestSkVariantArray::TestRejectManualEntry() {
	tString wTitle = "TestRejectManualEntry";
	CPPUNIT_ASSERT_MESSAGE(wTitle + " cell value rejects array", !m_Api->CellValue("A1", MakeIntGrid()));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " cell stays empty", m_Api->CellValue("A1").IsNull());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " undo cell value rejects array", !m_Api->UndoCellValue("A1", MakeIntGrid()));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " undo leaves cell empty", m_Api->CellValue("A1").IsNull());

	EnsureFactClass("A1");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " attribute accepts array",
		m_Api->UndoCellAttribute("A1", "Items", MakeStringList()));
	tVariant wItems = m_Api->CellAttributeValue("A1", "Items");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " items stored", wItems.IsArray() && (wItems.Array()->Count() == 2));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " other attribute accepts array",
		m_Api->UndoCellAttribute("A1", "Tags", MakeIntGrid()));
	tVariant wTags = m_Api->CellAttributeValue("A1", "Tags");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " tags stored", wTags.IsArray() && (wTags.Array()->At(1, 1).Int() == 4));
}

void TestSkVariantArray::TestStoreAndCopy() {
	tString wTitle = "TestStoreAndCopy";
	EnsureFactClass("A1");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " set", m_Api->UndoCellAttribute("A1", "Items", MakeIntGrid()));
	tVariant wValue = m_Api->CellAttributeValue("A1", "Items");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " stored type", wValue.IsArray());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " stored 1,1", wValue.Array()->At(1, 1).Int() == 4);

	CPPUNIT_ASSERT_MESSAGE(wTitle + " copy formula", m_Api->UndoCellValue("B1", tVariant(tString("=A1.Items"))));
	tVariant wCopy = m_Api->CellValue("B1");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " formula keeps array", wCopy.IsArray());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " formula value", wCopy.Array()->At(0, 1).Int() == 2);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " no spill to C1", m_Api->CellValue("C1").IsNull());
}

void TestSkVariantArray::TestFormulaOperators() {
	tString wTitle = "TestFormulaOperators";
	EnsureFactClass("A1");
	m_Api->UndoCellAttribute("A1", "Items", MakeIntGrid());

	CPPUNIT_ASSERT_MESSAGE(wTitle + " plus", m_Api->UndoCellValue("B1", tVariant(tString("=A1.Items+10"))));
	tVariant wPlus = m_Api->CellValue("B1");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " plus type", wPlus.IsArray());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " plus 0,0", wPlus.Array()->At(0, 0).Int() == 11);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " plus 1,1", wPlus.Array()->At(1, 1).Int() == 14);

	CPPUNIT_ASSERT_MESSAGE(wTitle + " minus", m_Api->UndoCellValue("B2", tVariant(tString("=A1.Items-1"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " minus value", m_Api->CellValue("B2").Array()->At(0, 1).Int() == 1);

	CPPUNIT_ASSERT_MESSAGE(wTitle + " times", m_Api->UndoCellValue("B3", tVariant(tString("=A1.Items*2"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " times value", m_Api->CellValue("B3").Array()->At(1, 0).Int() == 6);

	CPPUNIT_ASSERT_MESSAGE(wTitle + " divide", m_Api->UndoCellValue("B4", tVariant(tString("=A1.Items/2"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " divide value", m_Api->CellValue("B4").Array()->At(1, 1).Double() == 2.0);

	CPPUNIT_ASSERT_MESSAGE(wTitle + " unary", m_Api->UndoCellValue("B5", tVariant(tString("=-A1.Items"))));
	tVariant wNeg = m_Api->CellValue("B5");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " unary type", wNeg.IsArray());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " unary value", wNeg.Array()->At(0, 0).Int() == -1);

	CPPUNIT_ASSERT_MESSAGE(wTitle + " compare", m_Api->UndoCellValue("B6", tVariant(tString("=A1.Items>2"))));
	tVariant wCmp = m_Api->CellValue("B6");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " compare type", wCmp.IsArray());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " compare false", wCmp.Array()->At(0, 0).Bool() == false);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " compare true", wCmp.Array()->At(1, 1).Bool() == true);

	// Two stored arrays whose shapes cannot be broadcast (2x2 {1,2;3,4} against 3x1 {2;3;9}): the columns
	// broadcast, and as in Excel the result keeps the larger extent (3x2) with #N/A on the row that the
	// 2x2 array does not cover.
	tVariant wTall;
	wTall.SetArray(3, 1);
	wTall.Array()->Set(0, 0, tVariant(2));
	wTall.Array()->Set(1, 0, tVariant(3));
	wTall.Array()->Set(2, 0, tVariant(9));
	EnsureFactClass("A2");
	m_Api->UndoCellAttribute("A2", "Items", wTall);
	auto wIsNA = [](const tVariant& sArray, tIndex sRow, tIndex sCol) -> tBool {
		const tVariant& wCell = sArray.Array()->At(sRow, sCol);
		return(wCell.IsError() && (wCell.Error().Code() == tTypeError::t_na));
	};

	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch plus", m_Api->UndoCellValue("B7", tVariant(tString("=A1.Items+A2.Items"))));
	tVariant wMismatchPlus = m_Api->CellValue("B7");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch plus type", wMismatchPlus.IsArray());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch plus shape",
		(wMismatchPlus.Array()->Rows() == 3) && (wMismatchPlus.Array()->Cols() == 2));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch plus 0,0", wMismatchPlus.Array()->At(0, 0).Int() == 3);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch plus 1,1", wMismatchPlus.Array()->At(1, 1).Int() == 7);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch plus 2,0 #N/A", wIsNA(wMismatchPlus, 2, 0));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch plus 2,1 #N/A", wIsNA(wMismatchPlus, 2, 1));

	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch compare", m_Api->UndoCellValue("B8", tVariant(tString("=A1.Items>=A2.Items"))));
	tVariant wMismatchCmp = m_Api->CellValue("B8");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch compare type", wMismatchCmp.IsArray());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch compare shape",
		(wMismatchCmp.Array()->Rows() == 3) && (wMismatchCmp.Array()->Cols() == 2));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch compare 0,0", wMismatchCmp.Array()->At(0, 0).Bool() == false);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch compare 1,1", wMismatchCmp.Array()->At(1, 1).Bool() == true);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch compare 2,0 #N/A", wIsNA(wMismatchCmp, 2, 0));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch compare 2,1 #N/A", wIsNA(wMismatchCmp, 2, 1));

	// Shorter operand on the right side of the result: same extent.
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch equal", m_Api->UndoCellValue("B9", tVariant(tString("=A2.Items=A1.Items"))));
	tVariant wMismatchEq = m_Api->CellValue("B9");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch equal shape",
		wMismatchEq.IsArray() && (wMismatchEq.Array()->Rows() == 3) && (wMismatchEq.Array()->Cols() == 2));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch equal 0,0", wMismatchEq.Array()->At(0, 0).Bool() == false);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch equal 0,1", wMismatchEq.Array()->At(0, 1).Bool() == true);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch equal 1,0", wMismatchEq.Array()->At(1, 0).Bool() == true);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " mismatch equal 2,1 #N/A", wIsNA(wMismatchEq, 2, 1));
}

void TestSkVariantArray::TestSumIndexRows() {
	tString wTitle = "TestSumIndexRows";
	EnsureFactClass("A1");
	m_Api->UndoCellAttribute("A1", "Items", MakeIntGrid());

	CPPUNIT_ASSERT_MESSAGE(wTitle + " sum", m_Api->UndoCellValue("C1", tVariant(tString("=SUM(A1.Items)"))));
	tVariant wSum = m_Api->CellValue("C1");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " sum value", wSum.IsInt() && (wSum.Int() == 10));

	CPPUNIT_ASSERT_MESSAGE(wTitle + " index", m_Api->UndoCellValue("C2", tVariant(tString("=INDEX(A1.Items,2,1)"))));
	tVariant wIndex = m_Api->CellValue("C2");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " index value", wIndex.IsInt() && (wIndex.Int() == 3));

	CPPUNIT_ASSERT_MESSAGE(wTitle + " rows", m_Api->UndoCellValue("C3", tVariant(tString("=ROWS(A1.Items)"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " rows value", m_Api->CellValue("C3").Int() == 2);

	CPPUNIT_ASSERT_MESSAGE(wTitle + " columns", m_Api->UndoCellValue("C4", tVariant(tString("=COLUMNS(A1.Items)"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " columns value", m_Api->CellValue("C4").Int() == 2);

	EnsureFactClass("A2");
	m_Api->UndoCellAttribute("A2", "Items", MakeStringList());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " index list", m_Api->UndoCellValue("C5", tVariant(tString("=INDEX(A2.Items,2)"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " index list value",
		m_Api->CellValue("C5").String() == "beta");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " rows list", m_Api->UndoCellValue("C6", tVariant(tString("=ROWS(A2.Items)"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " rows list value", m_Api->CellValue("C6").Int() == 2);

	// A stored array feeds a dynamic-array function as an array, not as a single value:
	// TAKE keeps the first row {1,2} and DROP the second one {3,4}.
	CPPUNIT_ASSERT_MESSAGE(wTitle + " take", m_Api->UndoCellValue("C7", tVariant(tString("=SUM(TAKE(A1.Items,1))"))));
	tVariant wTake = m_Api->CellValue("C7");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " take value", wTake.IsInt() && (wTake.Int() == 3));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " drop", m_Api->UndoCellValue("C8", tVariant(tString("=SUM(DROP(A1.Items,1))"))));
	tVariant wDrop = m_Api->CellValue("C8");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " drop value", wDrop.IsInt() && (wDrop.Int() == 7));
}

void TestSkVariantArray::TestAttributeArray() {
	tString wTitle = "TestAttributeArray";
	EnsureFactClass("A1");
	m_Api->UndoCellAttribute("A1", "Concept", tVariant(tString("equity")));
	m_Api->UndoCellAttribute("A1", "Items", MakeStringList());

	tVariant wConcept = m_Api->CellAttributeValue("A1", "Concept");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " concept", wConcept.String() == "equity");

	tVariant wItems = m_Api->CellAttributeValue("A1", "Items");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " items type", wItems.IsArray());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " items 0", wItems.Array()->At(0, 0).String() == "alpha");

	CPPUNIT_ASSERT_MESSAGE(wTitle + " rows attr", m_Api->UndoCellValue("B1", tVariant(tString("=ROWS(A1.Items)"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " rows attr value", m_Api->CellValue("B1").Int() == 2);

	CPPUNIT_ASSERT_MESSAGE(wTitle + " index attr", m_Api->UndoCellValue("B2", tVariant(tString("=INDEX(A1.Items,1)"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " index attr value",
		m_Api->CellValue("B2").String() == "alpha");
}

void TestSkVariantArray::TestJsonAndUndo() {
	tString wTitle = "TestJsonAndUndo";
	EnsureFactClass("A1");
	m_Api->UndoCellAttribute("A1", "Items", MakeIntGrid());
	tVariant wBefore = m_Api->CellAttributeValue("A1", "Items");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " undo set", wBefore.IsArray() && (wBefore.Array()->At(0, 0).Int() == 1));

	tVariant wReplacement;
	wReplacement.SetArray(1, 1);
	wReplacement.Array()->Set(0, 0, tVariant(7));
	m_Api->UndoCellAttribute("A1", "Items", wReplacement);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " overwritten", m_Api->CellAttributeValue("A1", "Items").Array()->At(0, 0).Int() == 7);
	m_Api->Undo();
	tVariant wRestored = m_Api->CellAttributeValue("A1", "Items");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " undo restore", wRestored.IsArray() && (wRestored.Array()->At(1, 1).Int() == 4));

	tWorkBook* wWorkBook = m_Api->ActiveWorkBook();
	CPPUNIT_ASSERT_MESSAGE(wTitle + " workbook", wWorkBook != nullptr);
	tString wJson = m_Api->WriteJson(wWorkBook->Uri());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " json has array tag", wJson.find("\"t\":\"a\"") != tString::npos);

	m_Api->NewWorkBook("wwww.skeema.fr/w2");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " read json", m_Api->ReadJson(wJson));
	tVariant wLoaded = m_Api->CellAttributeValue("A1", "Items");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " loaded type", wLoaded.IsArray());
	CPPUNIT_ASSERT_MESSAGE(wTitle + " loaded value", wLoaded.Array()->At(0, 1).Int() == 2);
}

void TestSkVariantArray::TestParserIndex() {
	tString wTitle = "TestParserIndex";
	EnsureFactClass("A1");
	EnsureFactClass("A2");
	m_Api->UndoCellAttribute("A1", "Items", MakeIntGrid());
	m_Api->UndoCellAttribute("A2", "Items", MakeStringList());

	CPPUNIT_ASSERT_MESSAGE(wTitle + " 2d", m_Api->UndoCellValue("C1", tVariant(tString("=A1.Items[2,1]"))));
	tVariant w2d = m_Api->CellValue("C1");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " 2d value", w2d.IsInt() && (w2d.Int() == 3));

	CPPUNIT_ASSERT_MESSAGE(wTitle + " 1d row", m_Api->UndoCellValue("C2", tVariant(tString("=A1.Items[2]"))));
	tVariant wRow = m_Api->CellValue("C2");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " 1d row value", wRow.IsInt() && (wRow.Int() == 3));

	CPPUNIT_ASSERT_MESSAGE(wTitle + " list", m_Api->UndoCellValue("C3", tVariant(tString("=A2.Items[2]"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " list value",
		m_Api->CellValue("C3").String() == "beta");

	EnsureFactClass("B12");
	m_Api->UndoCellAttribute("B12", "Concept", tVariant(tString("equity")));
	m_Api->UndoCellAttribute("B12", "Items", MakeStringList());

	CPPUNIT_ASSERT_MESSAGE(wTitle + " attr", m_Api->UndoCellValue("C4", tVariant(tString("=B12.Items[1]"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " attr value",
		m_Api->CellValue("C4").String() == "alpha");

	CPPUNIT_ASSERT_MESSAGE(wTitle + " expr", m_Api->UndoCellValue("C5", tVariant(tString("=A1.Items[1+1,1]"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " expr value", m_Api->CellValue("C5").Int() == 3);

	CPPUNIT_ASSERT_MESSAGE(wTitle + " ref index", m_Api->UndoCellValue("D1", tVariant(tInt(2))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " cell index", m_Api->UndoCellValue("C6", tVariant(tString("=A1.Items[D1,1]"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " cell index value", m_Api->CellValue("C6").Int() == 3);

	CPPUNIT_ASSERT_MESSAGE(wTitle + " oob formula", m_Api->UndoCellValue("C7", tVariant(tString("=A1.Items[9,1]"))));
	tVariant wOob = m_Api->CellValue("C7");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " oob error", wOob.IsError());

	tString wFormula = m_Api->Formula("C1");
	tBool wHasIndex = (wFormula.find("[2,1]") != tString::npos)
		|| (wFormula.find("[2;1]") != tString::npos);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " formula str " + wFormula, wHasIndex);
}

void TestSkVariantArray::TestKeyLookup() {
	tString wTitle = "TestKeyLookup";
	EnsureFactClass("A1");
	m_Api->UndoCellAttribute("A1", "Dimensions", MakeDimensionTable());
	EnsureFactClass("A2");
	m_Api->UndoCellAttribute("A2", "Items", MakeIntGrid());
	EnsureFactClass("A3");
	m_Api->UndoCellAttribute("A3", "Items", MakeStringList());

	// Numeric indexes stay positional.
	CPPUNIT_ASSERT_MESSAGE(wTitle + " numeric 2d", m_Api->UndoCellValue("C1", tVariant(tString("=A2.Items[2,1]"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " numeric 2d value",
		m_Api->CellValue("C1").IsInt() && (m_Api->CellValue("C1").Int() == 3));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " numeric list", m_Api->UndoCellValue("C2", tVariant(tString("=A3.Items[2]"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " numeric list value", m_Api->CellValue("C2").String() == "beta");

	CPPUNIT_ASSERT_MESSAGE(wTitle + " key CUR", m_Api->UndoCellValue("D1", tVariant(tString("=A1.Dimensions[\"CUR\"]"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " key CUR value", m_Api->CellValue("D1").String() == "EUR");

	CPPUNIT_ASSERT_MESSAGE(wTitle + " key REC", m_Api->UndoCellValue("D2", tVariant(tString("=A1.Dimensions[\"REC\"]"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " key REC value", m_Api->CellValue("D2").String() == "x1");

	CPPUNIT_ASSERT_MESSAGE(wTitle + " key CUR col 3",
		m_Api->UndoCellValue("D3", tVariant(tString("=A1.Dimensions[\"CUR\",3]"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " key CUR col 3 value",
		m_Api->CellValue("D3").IsBool() && (m_Api->CellValue("D3").Bool() == false));

	CPPUNIT_ASSERT_MESSAGE(wTitle + " local name qOOR",
		m_Api->UndoCellValue("D4", tVariant(tString("=A1.Dimensions[\"qOOR\",2]"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " local name qOOR value", m_Api->CellValue("D4").String() == "FR-K1");

	CPPUNIT_ASSERT_MESSAGE(wTitle + " missing key",
		m_Api->UndoCellValue("D5", tVariant(tString("=A1.Dimensions[\"ZZZ\"]"))));
	tVariant wMissing = m_Api->CellValue("D5");
	CPPUNIT_ASSERT_MESSAGE(wTitle + " missing key #N/A",
		wMissing.IsError() && (wMissing.Error().Code() == tTypeError::t_na));

	CPPUNIT_ASSERT_MESSAGE(wTitle + " compare true",
		m_Api->UndoCellValue("D6", tVariant(tString("=A1.Dimensions[\"CUR\"]=\"EUR\""))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " compare true value",
		m_Api->CellValue("D6").IsBool() && (m_Api->CellValue("D6").Bool() == true));

	CPPUNIT_ASSERT_MESSAGE(wTitle + " compare false",
		m_Api->UndoCellValue("D7", tVariant(tString("=A1.Dimensions[\"CUR\"]=\"USD\""))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " compare false value",
		m_Api->CellValue("D7").IsBool() && (m_Api->CellValue("D7").Bool() == false));

	CPPUNIT_ASSERT_MESSAGE(wTitle + " key cell", m_Api->UndoCellValue("B1", tVariant(tString("CUR"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " key from cell",
		m_Api->UndoCellValue("D8", tVariant(tString("=A1.Dimensions[B1]"))));
	CPPUNIT_ASSERT_MESSAGE(wTitle + " key from cell value", m_Api->CellValue("D8").String() == "EUR");

	tString wFormula = m_Api->Formula("D1");
	tBool wHasKey = (wFormula.find("[\"CUR\"]") != tString::npos);
	CPPUNIT_ASSERT_MESSAGE(wTitle + " formula str " + wFormula, wHasKey);
}

void TestSkVariantArray::setUp() {
	m_Application = tApplication::Instance();
	m_Api = new tApi;
	m_Api->IsUndoActif(true);
	m_Api->NewWorkBook("wwww.skeema.fr/w1");
	m_Api->RegisterClassAttribute("Fact", "Fact", "Test");
	m_Api->AddProperty("Concept", "string", "Concept", 0, "");
}

void TestSkVariantArray::tearDown() {
	delete(m_Api);
	tClassFactory::Instance()->Clear();
}
