#include "TestObject.h"

int TestObject::aliveCount = 0;

TestObject::TestObject(int id, double value)
{
	this->id = id;
	this->value = value;
	aliveCount++;
	cout << "  [TestObject #" << this->id << " created, value = " << this->value << "]" << endl;
}

TestObject::~TestObject()
{
	aliveCount--;
	cout << "  [TestObject #" << this->id << " destroyed]" << endl;
}

int TestObject::GetId() const
{
	return this->id;
}

double TestObject::GetValue() const
{
	return this->value;
}

void TestObject::SetValue(double value)
{
	this->value = value;
}

void TestObject::Print() const
{
	cout << "  TestObject #" << this->id << " (value = " << this->value << ")" << endl;
}

int TestObject::GetAliveCount()
{
	return aliveCount;
}
