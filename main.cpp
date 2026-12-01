#include <iostream>
#include "UniquePtr.h"
#include "SharedPtr.h"
#include "TestObject.h"

using namespace std;

template <class T>
T&& MovePtr(T& obj)
{
	return static_cast<T&&>(obj);
}

void TestUniquePtr()
{
	cout << "\n==========================================" << endl;
	cout << "          TEST: UniquePtr" << endl;
	cout << "==========================================" << endl;

	cout << "\n1. Default constructor and bool check:" << endl;
	UniquePtr<TestObject> emptyPtr;
	cout << "  emptyPtr is " << (emptyPtr ? "not null" : "null") << endl;
	cout << "  emptyPtr.get() == nullptr: " << (emptyPtr.get() == nullptr ? "true" : "false") << endl;

	cout << "\n2. Creation and access via -> and *:" << endl;
	UniquePtr<TestObject> ptr1(new TestObject(1, 10.5));
	cout << "  ptr1 is " << (ptr1 ? "not null" : "null") << endl;
	ptr1->Print();
	(*ptr1).SetValue(25.75);
	cout << "  After (*ptr1).SetValue(25.75):" << endl;
	ptr1->Print();

	cout << "\n3. Move constructor:" << endl;
	UniquePtr<TestObject> ptr2(MovePtr(ptr1));
	cout << "  ptr1 after move is " << (ptr1 ? "not null" : "null") << endl;
	cout << "  ptr2 after move:" << endl;
	ptr2->Print();

	cout << "\n4. Move assignment:" << endl;
	UniquePtr<TestObject> ptr3(new TestObject(2, 99.9));
	cout << "  Moving ptr2 into ptr3 (old object #2 should be destroyed):" << endl;
	ptr3 = MovePtr(ptr2);
	cout << "  ptr2 after move assignment is " << (ptr2 ? "not null" : "null") << endl;
	cout << "  ptr3 after move assignment:" << endl;
	ptr3->Print();

	cout << "\n5. reset() with new object and reset() to null:" << endl;
	ptr3.reset(new TestObject(3, 55.0));
	ptr3->Print();
	cout << "  Calling ptr3.reset():" << endl;
	ptr3.reset();
	cout << "  ptr3 is " << (ptr3 ? "not null" : "null") << endl;

	cout << "\n6. release() and manual cleanup:" << endl;
	UniquePtr<TestObject> ptr4(new TestObject(4, 42.0));
	TestObject* rawPtr = ptr4.release();
	cout << "  ptr4 after release() is " << (ptr4 ? "not null" : "null") << endl;
	cout << "  rawPtr still valid:" << endl;
	rawPtr->Print();
	delete rawPtr;

	cout << "\n7. swap():" << endl;
	UniquePtr<TestObject> swapA(new TestObject(5, 100.0));
	UniquePtr<TestObject> swapB(new TestObject(6, 200.0));
	cout << "  Before swap:" << endl;
	swapA->Print();
	swapB->Print();
	swapA.swap(swapB);
	cout << "  After swap:" << endl;
	swapA->Print();
	swapB->Print();

	cout << "\n8. UniquePtr with primitive type (int):" << endl;
	UniquePtr<int> intPtr(new int(123));
	cout << "  *intPtr = " << *intPtr << endl;
	*intPtr = 456;
	cout << "  Updated *intPtr = " << *intPtr << endl;

	cout << "\n9. Leaving scope (swapA and swapB should be destroyed automatically):" << endl;
}

void TestSharedPtr()
{
	cout << "\n==========================================" << endl;
	cout << "          TEST: SharedPtr" << endl;
	cout << "==========================================" << endl;

	cout << "\n1. Default constructor:" << endl;
	SharedPtr<TestObject> emptyPtr;
	cout << "  emptyPtr is " << (emptyPtr ? "not null" : "null") << endl;
	cout << "  use_count = " << emptyPtr.use_count() << ", unique = " << (emptyPtr.unique() ? "true" : "false") << endl;

	cout << "\n2. Creation and access via -> and *:" << endl;
	SharedPtr<TestObject> sp1(new TestObject(10, 3.14));
	cout << "  sp1 use_count = " << sp1.use_count() << ", unique = " << (sp1.unique() ? "true" : "false") << endl;
	sp1->Print();
	(*sp1).SetValue(6.28);
	cout << "  After (*sp1).SetValue(6.28):" << endl;
	sp1->Print();

	cout << "\n3. Copy constructor and nested scope:" << endl;
	SharedPtr<TestObject> sp2(sp1);
	cout << "  After sp2(sp1): sp1.use_count = " << sp1.use_count() << ", sp2.use_count = " << sp2.use_count() << endl;
	cout << "  sp1.unique = " << (sp1.unique() ? "true" : "false") << endl;
	{
		SharedPtr<TestObject> sp3 = sp2;
		cout << "  Inside inner scope sp3 = sp2: use_count = " << sp3.use_count() << endl;
		sp3->SetValue(9.99);
	}
	cout << "  After leaving inner scope: sp1.use_count = " << sp1.use_count() << endl;
	sp1->Print();

	cout << "\n4. Copy assignment:" << endl;
	SharedPtr<TestObject> sp4(new TestObject(11, 77.7));
	cout << "  Assigning sp4 = sp1 (object #11 should be destroyed):" << endl;
	sp4 = sp1;
	cout << "  sp1.use_count = " << sp1.use_count() << ", sp4.use_count = " << sp4.use_count() << endl;
	sp4 = sp2;
	cout << "  After sp4 = sp2 (same underlying object): sp1.use_count = " << sp1.use_count() << endl;

	cout << "\n5. Move constructor and move assignment:" << endl;
	SharedPtr<TestObject> spMoved(MovePtr(sp4));
	cout << "  sp4 after move constructor: use_count = " << sp4.use_count() << ", is " << (sp4 ? "not null" : "null") << endl;
	cout << "  spMoved use_count = " << spMoved.use_count() << endl;
	SharedPtr<TestObject> spTarget;
	spTarget = MovePtr(spMoved);
	cout << "  spMoved after move assignment: use_count = " << spMoved.use_count() << endl;
	cout << "  spTarget use_count = " << spTarget.use_count() << endl;

	cout << "\n6. reset() behavior:" << endl;
	spTarget.reset();
	cout << "  After spTarget.reset(): spTarget.use_count = " << spTarget.use_count() << ", sp1.use_count = " << sp1.use_count() << endl;
	sp2.reset(new TestObject(12, 50.5));
	cout << "  After sp2.reset(new #12): sp1.use_count = " << sp1.use_count() << ", sp2.use_count = " << sp2.use_count() << endl;
	cout << "  sp1.unique = " << (sp1.unique() ? "true" : "false") << endl;

	cout << "\n7. swap():" << endl;
	cout << "  Before swap: sp1 = #" << sp1->GetId() << " (count=" << sp1.use_count() << "), sp2 = #" << sp2->GetId() << " (count=" << sp2.use_count() << ")" << endl;
	sp1.swap(sp2);
	cout << "  After swap:  sp1 = #" << sp1->GetId() << " (count=" << sp1.use_count() << "), sp2 = #" << sp2->GetId() << " (count=" << sp2.use_count() << ")" << endl;

	cout << "\n8. SharedPtr with primitive type (double):" << endl;
	SharedPtr<double> d1(new double(12.34));
	SharedPtr<double> d2 = d1;
	*d2 = 56.78;
	cout << "  *d1 = " << *d1 << ", *d2 = " << *d2 << ", use_count = " << d1.use_count() << endl;

	cout << "\n9. Leaving scope (objects #10 and #12 should be destroyed automatically):" << endl;
}

int main()
{
	TestUniquePtr();
	cout << "\nAlive TestObjects after TestUniquePtr: " << TestObject::GetAliveCount() << endl;

	TestSharedPtr();
	cout << "\nAlive TestObjects after TestSharedPtr: " << TestObject::GetAliveCount() << endl;

	return 0;
}
