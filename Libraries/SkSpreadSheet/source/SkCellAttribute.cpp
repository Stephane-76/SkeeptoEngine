//=============================================================================
// SkSpreadSheet CellAttribute 
//=============================================================================
#include "../include/SkCellAttribute.hpp"
#include "../include/SkSheet.hpp"
#include "../include/SkColRowCellRange.hpp"

namespace SkSpreadSheet {

	// CellAttribute ==========================================================
	tCellAttribute::tCellAttribute() : tCell(), m_Name() {
		Type(tTypeItem::t_Attribute);
		// tCell() leaves m_RowAllocatorRef at -1. 0 means unbound host.
		m_RowAllocatorRef = 0;
		m_ColAllocatorRef = 0;
	}

	tCellAttribute::tCellAttribute(tString sName) : tCell(), m_Name(sName) {
		Type(tTypeItem::t_Attribute);
		// tCell() leaves m_RowAllocatorRef at -1. 0 means unbound host.
		m_RowAllocatorRef = 0;
		m_ColAllocatorRef = 0;
	}

	tCellAttribute::tCellAttribute(const tCellAttribute& sCellAttribute) : tCell(sCellAttribute) {
		Type(tTypeItem::t_Attribute);
		m_Name = sCellAttribute.m_Name;
		// tCell copy already copied m_RowAllocatorRef, which holds the host cell ref.
	}

	//tCellAttribute::~tCellAttribute() {}

	void tCellAttribute::Name(tString sName) { m_Name = sName; };
	tString tCellAttribute::Name() { return(m_Name()); }

	void tCellAttribute::Host(tCell* sHost) {
		if (sHost == nullptr) {
			m_RowAllocatorRef = 0;
			return;
		}
		// Keep the sheet ref so ColRowCellRange() still resolves after bind.
		m_ColRowCellRangeRef = sHost->ColRowCellRangeRef();
		tColRowCellRange* wGrid = sHost->ColRowCellRange();
		if (wGrid == nullptr) {
			m_RowAllocatorRef = 0;
			return;
		}
		// Reuse m_RowAllocatorRef for the host cell ref. See SkCellAttribute.hpp.
		m_RowAllocatorRef = wGrid->CellAllocatorRef(sHost->RowIndex(), sHost->ColIndex());
	}

	tCell* tCellAttribute::Host() const {
		if (m_RowAllocatorRef == 0) {
			return(nullptr);
		}
		tColRowCellRange* wGrid = ColRowCellRange();
		if (wGrid == nullptr) {
			return(nullptr);
		}
		return(wGrid->Cell(m_RowAllocatorRef));
	}

	const tString tCellAttribute::StrRef(tBool sSheetName) const {
        tStringStream wStream;
        if (sSheetName) wStream << Sheet()->Name()<<"!";
        wStream << Base10ToAlpha(ColIndex()) << RowIndex();
		wStream << "." << m_Name();
		return(wStream.str());
	}

    // Json ===============================================================
    /// @brief        Writer Json.
    /// @param[in]    sWriter Writer<StringBuffer>*
    void tCellAttribute::Json(Writer<StringBuffer>* sWriter,tBool sR1C1,tPoint* sDiff) {
        sWriter->StartObject();
        sWriter->Key("n");
        sWriter->String(m_Name().c_str());
        m_Value.Json(sWriter);
        if (Formula() != nullptr) {
            sWriter->Key("f"); sWriter->String(FormulaStr(sR1C1).c_str());
        }
        sWriter->EndObject();
    }


	tBool tCellAttribute::operator < (const tCellAttribute& sCellAttribute) const {
		return(m_Name() < sCellAttribute.m_Name());
	}

#ifdef _DEBUGSK
	tString tCellAttribute::Debug() {
		tStringStream wStream;
		wStream << "Attribute :" << StrRef() << ":" << FormulaStr() << "=" << Value() << endl;
		return(wStream.str());
	}
#endif

#ifdef checksp
	/// @brief      Check.
	void tCellAttribute::Check() {
		tCell::Check();
	}
#endif

}; // end of namespace
