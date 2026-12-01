#pragma once

template <class T>
class SharedPtr
{
	T* ptr;
	int* refCount;

	void cleanup();

public:
	explicit SharedPtr(T* p = nullptr);
	SharedPtr(const SharedPtr<T>& other);
	SharedPtr(SharedPtr<T>&& other);
	~SharedPtr();

	SharedPtr<T>& operator=(const SharedPtr<T>& other);
	SharedPtr<T>& operator=(SharedPtr<T>&& other);

	T& operator*() const;
	T* operator->() const;
	explicit operator bool() const;

	T* get() const;
	int use_count() const;
	bool unique() const;
	void reset(T* p = nullptr);
	void swap(SharedPtr<T>& other);
};

template <class T>
void SharedPtr<T>::cleanup()
{
	if (this->refCount != nullptr)
	{
		(*this->refCount)--;
		if (*this->refCount == 0)
		{
			delete this->ptr;
			delete this->refCount;
		}
		this->ptr = nullptr;
		this->refCount = nullptr;
	}
}

template <class T>
SharedPtr<T>::SharedPtr(T* p)
{
	if (p != nullptr)
	{
		this->ptr = p;
		this->refCount = new int(1);
	}
	else
	{
		this->ptr = nullptr;
		this->refCount = nullptr;
	}
}

template <class T>
SharedPtr<T>::SharedPtr(const SharedPtr<T>& other)
{
	this->ptr = other.ptr;
	this->refCount = other.refCount;
	if (this->refCount != nullptr)
	{
		(*this->refCount)++;
	}
}

template <class T>
SharedPtr<T>::SharedPtr(SharedPtr<T>&& other)
{
	this->ptr = other.ptr;
	this->refCount = other.refCount;
	other.ptr = nullptr;
	other.refCount = nullptr;
}

template <class T>
SharedPtr<T>::~SharedPtr()
{
	this->cleanup();
}

template <class T>
SharedPtr<T>& SharedPtr<T>::operator=(const SharedPtr<T>& other)
{
	if (this == &other)
	{
		return *this;
	}

	this->cleanup();

	this->ptr = other.ptr;
	this->refCount = other.refCount;
	if (this->refCount != nullptr)
	{
		(*this->refCount)++;
	}

	return *this;
}

template <class T>
SharedPtr<T>& SharedPtr<T>::operator=(SharedPtr<T>&& other)
{
	if (this == &other)
	{
		return *this;
	}

	this->cleanup();

	this->ptr = other.ptr;
	this->refCount = other.refCount;
	other.ptr = nullptr;
	other.refCount = nullptr;

	return *this;
}

template <class T>
T& SharedPtr<T>::operator*() const
{
	return *this->ptr;
}

template <class T>
T* SharedPtr<T>::operator->() const
{
	return this->ptr;
}

template <class T>
SharedPtr<T>::operator bool() const
{
	return this->ptr != nullptr;
}

template <class T>
T* SharedPtr<T>::get() const
{
	return this->ptr;
}

template <class T>
int SharedPtr<T>::use_count() const
{
	if (this->refCount != nullptr)
	{
		return *this->refCount;
	}
	return 0;
}

template <class T>
bool SharedPtr<T>::unique() const
{
	return this->use_count() == 1;
}

template <class T>
void SharedPtr<T>::reset(T* p)
{
	if (this->ptr == p && p != nullptr)
	{
		return;
	}

	this->cleanup();

	if (p != nullptr)
	{
		this->ptr = p;
		this->refCount = new int(1);
	}
}

template <class T>
void SharedPtr<T>::swap(SharedPtr<T>& other)
{
	T* tempPtr = this->ptr;
	this->ptr = other.ptr;
	other.ptr = tempPtr;

	int* tempCount = this->refCount;
	this->refCount = other.refCount;
	other.refCount = tempCount;
}
