//==============================================================================
// TestSkAllocator
// le 15/09/2021
//==============================================================================
#ifndef TestSkAllocator_hpp
#define TestSkAllocator_hpp

#include <cppunit/extensions/HelperMacros.h>

#include <SkApplication.hpp>


using namespace SkRoot;

class tTestAllocator : public tClass {
	public:
		static tInt s_NbConstruct;
		static tInt s_NbClear;
		static tInt s_NbDestroy;

		void*    Test1;
		void*	 Test2;
		tInt	 m_Int;
		tDouble m_Double;
		
		tVariant m_Variant1;
		
		tVariant m_Variant2;
		tVariant m_Variant3;
		tVariant m_Variant4;
		tVariant m_Variant5;
		

		tTestAllocator() : tClass(),
							Test1(nullptr),
							Test2(nullptr),
							m_Int(2),
							m_Double(3),
							m_Variant1("Coucou") ,
							m_Variant2(),
							m_Variant3(3),
							m_Variant4(4),
							m_Variant5(5) {
			s_NbConstruct++;
		}
		void Clear() {
			s_NbClear++;
		}
		virtual ~tTestAllocator() {
			s_NbDestroy++;
		}
		tTestAllocator& operator = (tTestAllocator& sSkTestAllocator) {
			Test1 = sSkTestAllocator.Test1;
			Test2 = sSkTestAllocator.Test2;
			m_Int = sSkTestAllocator.m_Int;
			m_Double = sSkTestAllocator.m_Double;
			m_Variant1 = sSkTestAllocator.m_Variant1;
			m_Variant2 = sSkTestAllocator.m_Variant2;
			m_Variant3 = sSkTestAllocator.m_Variant3;
			m_Variant4 = sSkTestAllocator.m_Variant4;
			m_Variant5 = sSkTestAllocator.m_Variant1;
			return(*this);
		}
		/*
		void Assign(SkTestAllocator& sSkTestAllocator) {
			Test1 = sSkTestAllocator.Test1;
			Test2 = sSkTestAllocator.Test2;
			m_Int = sSkTestAllocator.m_Int;
			m_Double = sSkTestAllocator.m_Double;
			m_Variant1 = sSkTestAllocator.m_Variant1;
		}
		*/
		void Delete() {
		}
};

class TestSkAllocator : public CPPUNIT_NS::TestFixture {
	// Sequence of tests
	CPPUNIT_TEST_SUITE(TestSkAllocator);

	CPPUNIT_TEST(TestAllocator);
	CPPUNIT_TEST(TestIsAllocated);
	CPPUNIT_TEST(TestReuseConstructsFreshObject);

	CPPUNIT_TEST_SUITE_END();
private:
	typedef tAllocator<tTestAllocator, tAllocatorRef, 10000> SkAllocatorTest;
	SkAllocatorTest m_Allocator;
	tApplication* m_Application;
public:
	TestSkAllocator();
private:
	void TestAllocator();
	/// IsAllocated() tells whether a pointer designates a live element without reading through it,
	/// so it stays valid for a stale pointer whose track was freed.
	void TestIsAllocated();
	/// The next Alloc destroys the deleted zombie and constructs a fresh T in the recycled slot.
	void TestReuseConstructsFreshObject();

public:
	void setUp();
	void tearDown();
};


#endif    /* TestSkRoot */
