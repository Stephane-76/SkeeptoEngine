//=============================================================================
// Skeema Variant
/**
* @page SkVariant
* @par
* @par Manage variants for all applications (like spreadsheet).
* @par  uses:
* @par		tInt			m_Int;
* @par		tBool			m_Bool;
* @par		tDouble		m_Double;
* @par		tSharedString* m_String;
* @par		tClassError*	m_Error;
* @par		tDate			m_Date;
* @par		tVirtualClass* m_Class;
* @par		tVariantArray* m_Array;
* @par
*/
//=============================================================================
#ifndef SkVariant_hpp
#define SkVariant_hpp

#include <limits.h>

#include "SkTypes.hpp"
#include "SkTypesClass.hpp"
#include "SkSharedString.hpp"
#include "SkException.hpp"

#ifdef __EMSCRIPTEN__
//#pragma message ("Emscripten")
#define __EMSCRIPTEN__32__
#endif	
#ifdef __wasm64__
//#pragma message("__wasm64__") 
#endif	

#ifdef __wasm32__
//#pragma message("__wasm32__")
#endif	


using namespace rapidjson;
namespace SkRoot {

    class tVariantArray;

    //! SKVariant Union Contains the different elements 8 bytes
    union tVariant_Union { 
        tInt			m_Int;
        tBool			m_Bool;
        tDouble			m_Double;
        tSharedString* 	m_String;
        tClassError*	m_Error;
        tDate			m_Date;
        tVirtualClass*  m_Class;
        tVariantArray*  m_Array;
    };

    //=========================================================================
    //! Type of Variant 
    enum class tVariantType : tChar {
        t_null,
        t_int,
        t_bool,
        t_double,
        t_string,
        t_error,
        t_date,
        t_class,
        t_array
    };

    tString VariantType2Str(tVariantType sVariantType);
    
    tVariantType Str2VariantType(tString sVariantType);
    
    //=========================================================================
    //! Variant 16 bytes (Element for storing multiple type of value). Used by SpreadSheet 
    class alignas(SkAlign) tVariant : public tClass {
    private:
        tVariantType  	m_Type;	 // 1 Bytes
        tShort			m_Extra; // 2 Bytes (bytes available for extra stockage) -32768 +32767
        tVariant_Union	m_Union; // 8 bytes
    public:
        inline void Assign(const tVariant& sVariant);
    public:
        /// @brief      Constructor
        tVariant();
        
        /// @brief      Constructor copy
        /// @param[in]  sVariant const tVariant&
        tVariant(const tVariant& sVariant);

        /// @brief      Constructor move: takes the payload (string, error, class, array) instead of
        ///             copying it; the source is left null
        /// @param[in]  sVariant tVariant&&
        tVariant(tVariant&& sVariant) noexcept;

        /// @brief      Constructor by Int
        /// @param[in]  sValue tInt
        tVariant(tInt sValue);

        /// @brief      Constructor by boolean
        /// @param[in]  sValue tBool
        tVariant(tBool sValue);
        
        /// @brief      Constructor by double
        /// @param[in]  sValue tDouble
        tVariant(tDouble sValue);
        
        /// @brief      Constructor by string
        /// @param[in]  sValue tString
        tVariant(tString sValue);
        
        /// @brief      Constructor by Char*
        /// @param[in]  sValue tChar*
        tVariant(tChar* sValue);
        
        /// @brief      Constructor by Class Error
        /// @param[in]  sValue tClassError
        tVariant(tClassError sValue);
        
        /// @brief      Constructor by const tChar
        /// @param[in]  sValue tChar*
        tVariant(const tChar* sValue);

        /// @brief      Constructor by Date
#ifndef __EMSCRIPTEN__32__  // For EmscriptEn 32 bits
        /// @param[in]  sValue tDate
        tVariant(tDate sValue);
#endif	
        /// @brief      Constructor by Virtual Class
        /// @param[in]  sValue tVirtualClass*
        tVariant(tVirtualClass* sValue);

        /// @brief      Constructor by array (deep copy)
        /// @param[in]  sValue const tVariantArray&
        tVariant(const tVariantArray& sValue);

        /// @brief      Constructor by array (move: takes the cells, the source becomes 0x0)
        /// @param[in]  sValue tVariantArray&&
        tVariant(tVariantArray&& sValue);
        
        /// @brief      Destructor
        virtual ~tVariant();

        /// @brief      Clear (String Class...)
        void Clear();

        /// @brief      Return String value
        /// @return     tString
        tString Str() const;
        
        /// @brief      Return type
        /// @return     tVariantType
        tVariantType Type() const;

		/// @brief    Set integer
        /// @param[in]  sValue tInt
        void SetInt(tInt sValue);

        /// @brief Get integer value
        /// @return tInt
        tInt Int() const;

        /// @brief    Set boolean
        /// @param[in]  sValue tBool
		void SetBool(tBool sValue);

        /// @brief Get boolean value
        /// @return tBool
        tBool Bool() const;

       
		 /// @brief    Set double
        /// @param[in]  sValue tDouble
		void SetDouble(tDouble sValue);

        /// @brief Get double value
        /// @return tDouble
        tDouble Double() const;

		 /// @brief    Set String
        /// @param[in]  sValue tString
        void SetString(tString sValue);

        /// @brief Get string value
        /// @return tString
        tString String() const;

		/// @brief    Set Char
        /// @param[in]  sValue tChar
        void SetChar(tChar* sValue);

        /// @brief    Set Error
        /// @param[in]  sValue tClassError
		void SetError(tClassError sValue);

        /// @brief Get error value
        /// @return tClassError
        tClassError Error() const;

		/// @brief    Set Date
        /// @param[in]  sValue tDate
        void SetDate(tDate sValue);

        /// @brief Get date value
        /// @return tDate
        tDate Date() const;

		    /// @brief Get Class
        /// @ret
        void SetClass(tVirtualClass* sValue);

        /// @brief Get class value
        /// @return tVirtualClass*
        tVirtualClass* Class() const;
        
        template<class T>
        T* Class() const {
            if (m_Type==tVariantType::t_class) {
                return(dynamic_cast<T*>(m_Union.m_Class));
            }
            return(nullptr);
        }

        /// @brief    Set an empty array of the given shape
        /// @param[in]  sRows tIndex
        /// @param[in]  sCols tIndex
        void SetArray(tIndex sRows, tIndex sCols);

        /// @brief    Set array (deep copy)
        /// @param[in]  sValue const tVariantArray&
        void SetArray(const tVariantArray& sValue);

        /// @brief    Set array (move: takes the cells, the source becomes 0x0)
        /// @param[in]  sValue tVariantArray&&
        void SetArray(tVariantArray&& sValue);

        /// @brief Get array value
        /// @return tVariantArray*
        tVariantArray* Array() const;

        tShort Extra() const;
        void Extra(tShort sValue);
        
        tBool IsNull() const;
        tBool IsInt() const;
        tBool IsBool() const;
        tBool IsDouble() const;
        tBool IsString() const;
        tBool IsError() const;
        tBool IsDate() const;
        
        tBool IsClass() const;
        tBool IsArray() const;
        
        tBool IsNumeric() const;
        tBool IsNumericOrNull() const;
        
        tDouble Numeric() const;
        tDouble NumericOrNull() const;
        
        tBool IsExcelNull() const;
        
        tBool HasFormula() const;

        tVariantType Parse(tString sValue);

        /// @brief      Return formula =formula
        /// @return     tString
        tString Formula() const;
        
        /// @brief      Return FormatString
        /// @param[in]  sFormatString  tString
        /// @return     tString
        tString FormatString(tFormatString* sFormatString) const;
        
        /// @brief        Retun Input string
        /// @param[in]  sFormatString  tString
        /// @return       tString
        tString InputString(tFormatString* sFormatString) const;
        
        // Json ==============================================================
        /// @brief		Writer Json. 
        /// @param[in]	sWriter Writer<StringBuffer>*
        void Json(Writer<StringBuffer>* sWriter) const;

        /// @brief		Reader Json Class. 
        /// @param[in]	sValue Value&
        void JsonClass(const rapidjson::Value& sValue);

        /// @brief		Reader Json. 
        /// @param[in]	sValue Value&
        void Json(const rapidjson::Value& sValue);
        
        // React =============================================================
        /// @brief        Writer Json for Javasript.
        /// @param[in]    sWriter Writer<StringBuffer>*
        virtual void JsonJavaScript(Writer<StringBuffer>* sWriter) const;
        
        /// @brief      Copy assignment (deep copy of the payload)
        /// @return     tVariant& this variant (a reference: returning a copy cloned the payload again)
        virtual tVariant& operator = (const tVariant& sVariant);

        /// @brief      Move assignment: takes the payload instead of copying it; the source is left null
        /// @return     tVariant& this variant
        tVariant& operator = (tVariant&& sVariant) noexcept;

        tBool operator == (const tVariant& sVariant) const;
        tBool operator != (const tVariant& sVariant) const;
        tBool operator < (const tVariant& sVariant) const;
        tBool operator <= (const tVariant& sVariant) const;
        tBool operator > (const tVariant& sVariant) const;
        tBool operator >= (const tVariant& sVariant) const;

        tBool operator || (const tVariant& sVariant) const;
        tBool operator && (const tVariant& sVariant) const;
        tBool operator ! () const;
        
        // friend method ======================================================
        friend tVariant operator+(const tVariant& sVariant1, const tVariant& sVariant2);
        friend tVariant operator-(const tVariant& sVariant1, const tVariant& sVariant2);
        friend tVariant operator*(const tVariant& sVariant1, const tVariant& sVariant2);
        friend tVariant operator/(const tVariant& sVariant1, const tVariant& sVariant2);
        // Excel "&" concatenation operator: coerces both operands to text
        // before concatenating (unlike "+", which keeps numeric semantics).
        friend tVariant Ampersand(const tVariant& sVariant1, const tVariant& sVariant2);
        // Excel exponentiation (operator ^ and POWER). #NUM! when the result is not real or not finite.
        friend tVariant VariantPower(const tVariant& sBase, const tVariant& sExponent);
    };

    typedef vector<tVariant> tVectorVariant;
    typedef stack<tVariant> tStackVariant;

    ostream& operator<<(ostream& sStream, const tVariant& sValue);

    //=========================================================================
    //! Two-dimensional array of variants, row-major. The single array type of the engine:
    //!  - stored in a tVariant (t_array): the size lives here, not in tVariant, and the
    //!    variant owns it like a string (copy is deep, Clear deletes the object);
    //!  - carried on the evaluation stack (tStackType::t_Array) as a transient dynamic-array
    //!    result (SEQUENCE, SORT, ...) that is spilled to the grid at the end of the calculation.
    //! An empty array is always 0x0: a shape with a dimension <= 0 collapses to it.
    //! Nested arrays are not allowed: a cell of the array cannot itself be an array.
    class tVariantArray : public tClass {
    private:
        tIndex m_Rows;
        tIndex m_Cols;
        tVectorVariant m_Values;

        //! Shared null variant returned by the read-only At() when out of range.
        static const tVariant& OutOfRangeNull();
    public:
        /// @brief Constructor (empty 0x0)
        tVariantArray();

        /// @brief Constructor with shape; cells start as null
        /// @param[in] sRows tIndex
        /// @param[in] sCols tIndex
        tVariantArray(tIndex sRows, tIndex sCols);

        /// @brief Copy constructor (deep)
        /// @param[in] sArray const tVariantArray&
        tVariantArray(const tVariantArray& sArray);

        /// @brief Move constructor: takes the storage, the source becomes 0x0
        /// @param[in] sArray tVariantArray&&
        tVariantArray(tVariantArray&& sArray) noexcept;

        /// @brief Destructor
        ~tVariantArray();

        /// @brief Copy assignment (deep)
        /// @param[in] sArray const tVariantArray&
        tVariantArray& operator=(const tVariantArray& sArray);

        /// @brief Move assignment: takes the storage, the source becomes 0x0
        /// @param[in] sArray tVariantArray&&
        tVariantArray& operator=(tVariantArray&& sArray) noexcept;

        // Accessors are defined here so array loops in formula functions stay inlined.
        tIndex Rows() const { return(m_Rows); }
        tIndex Cols() const { return(m_Cols); }
        tIndex Count() const { return(m_Rows * m_Cols); }

        /// @brief True when (row, col) is inside the array
        tBool InRange(tIndex sRow, tIndex sCol) const {
            return((sRow >= 0) && (sCol >= 0) && (sRow < m_Rows) && (sCol < m_Cols));
        }

        /// @brief Read-only value at (row, col). Out of range returns a shared null variant.
        const tVariant& At(tIndex sRow, tIndex sCol) const {
            if (!InRange(sRow, sCol)) {
                return(OutOfRangeNull());
            }
            return(m_Values[static_cast<tSize>(sRow) * static_cast<tSize>(m_Cols) + static_cast<tSize>(sCol)]);
        }

        /// @brief Mutable value at (row, col). Out of range throws tExceptionInternalError:
        ///        check InRange() first, or use Set() which ignores out-of-range writes.
        tVariant& At(tIndex sRow, tIndex sCol) {
            // A mutable reference must point at real storage: there is no cell to hand out here.
            if (!InRange(sRow, sCol)) {
                throw(tExceptionInternalError("tVariantArray::At out of range"));
            }
            return(m_Values[static_cast<tSize>(sRow) * static_cast<tSize>(m_Cols) + static_cast<tSize>(sCol)]);
        }

        /// @brief Write one cell. Out of range is ignored. A nested array is stored as #VALUE!.
        void Set(tIndex sRow, tIndex sCol, const tVariant& sValue);

        /// @brief Replace every nested array cell with #VALUE!. Arrays stay flat.
        void RejectNested();

        // Excel broadcasting: on each dimension the combined result takes the larger operand size.
        // An operand whose size is 1 on a dimension is reused for every index of the result (single
        // row / column); any other operand only covers its own extent, and the result cells that an
        // operand does not cover are #N/A (e.g. {1;2;3}+{10;20} gives {11;22;#N/A}).

        /// @brief Size of one dimension of the combined result for two operands
        /// @param[in]  sLeft tIndex
        /// @param[in]  sRight tIndex
        /// @return tIndex the larger size
        static tIndex BroadcastSize(tIndex sLeft, tIndex sRight) {
            return((sLeft > sRight) ? sLeft : sRight);
        }

        /// @brief True when an operand of size sSize on one dimension has a value at index sIndex of
        ///        the combined result: a size of 1 covers every index, any other size its own extent.
        /// @param[in]  sSize tIndex
        /// @param[in]  sIndex tIndex
        static tBool BroadcastCoversIndex(tIndex sSize, tIndex sIndex) {
            return((sSize == 1) || ((sIndex >= 0) && (sIndex < sSize)));
        }

        /// @brief Folds the shape of this array into a running result shape. Start the shape at 1x1
        ///        and call it once per operand to get the shape of the combined result.
        /// @param[in,out] sRows tIndex&
        /// @param[in,out] sCols tIndex&
        /// @return tBool false when this array is empty (the shape is then left unchanged)
        tBool BroadcastShape(tIndex& sRows, tIndex& sCols) const {
            if ((m_Rows <= 0) || (m_Cols <= 0)) {
                return(false);
            }
            sRows = BroadcastSize(sRows, m_Rows);
            sCols = BroadcastSize(sCols, m_Cols);
            return(true);
        }

        /// @brief True when this array has a value for the cell (row, col) of a broadcast result.
        ///        A result cell that one operand does not cover is #N/A.
        tBool BroadcastCovers(tIndex sRow, tIndex sCol) const {
            return(BroadcastCoversIndex(m_Rows, sRow) && BroadcastCoversIndex(m_Cols, sCol));
        }

        /// @brief Read-only value at (row, col) of a broadcast result: a dimension of size 1 is
        ///        reused for every index. Out of range (see BroadcastCovers) returns a shared null variant.
        const tVariant& AtBroadcast(tIndex sRow, tIndex sCol) const {
            return(At((m_Rows == 1) ? 0 : sRow, (m_Cols == 1) ? 0 : sCol));
        }

        void Json(Writer<StringBuffer>* sWriter) const;
        void Json(const rapidjson::Value& sValue);
        void JsonJavaScript(Writer<StringBuffer>* sWriter) const;
    };
    
    //=========================================================================
    //! Class Ancestor for Class Variant 
    class tVariantClass : public tVirtualClass {
    protected:
        tVariant m_Value;
    public:
        /// @brief Constructor
        tVariantClass();
        
        /// @brief Constructor with value
        /// @param[in] sValue tVariant
        tVariantClass(tVariant sValue); 
        
        /// @brief Copy constructor
        /// @param[in] sVariantClass const tVariantClass&
        tVariantClass(const tVariantClass& sVariantClass);

        /// @brief Clone derived class
        /// @return tVirtualClass*
        tVirtualClass* Clone() override;
        
        /// @brief Set value
        /// @param[in] sValue tVariant*
        void Value(tVariant* sValue) override;
        
        /// @brief Get value
        /// @return tVariant*
        tVariant* Value() override;
        
        // React =============================================================
        /// @brief        Writer Json for Javasript.
        /// @param[in]    sWriter Writer<StringBuffer>*
        void JsonJavaScript(Writer<StringBuffer>* sWriter) override;
        
        tVariant Operator_plus(tBool sLeft, const tVariant& sVariant) override;
        tVariant Operator_minus(tBool sLeft, const tVariant& sVariant) override;
        tVariant Operator_multiply(tBool sLeft, const tVariant& sVariant) override;
        tVariant Operator_divide(tBool sLeft, const tVariant& sVariant) override;
    };
    
    


}; // end of namespace ========================================================
#endif
