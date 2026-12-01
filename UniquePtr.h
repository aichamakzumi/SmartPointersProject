#pragma once

template <class T>
class UniquePtr
{
	T* ptr;

public:
	explicit UniquePtr(T* p = nullptr);
	UniquePtr(const UniquePtr<T>& other) = delete;
	UniquePtr(UniquePtr<T>&& other);
	~UniquePtr();

	UniquePtr<T>& operator=(const UniquePtr<T>& other) = delete;
	UniquePtr<T>& operator=(UniquePtr<T>&& other);

	T& operator*() const;
	T* operator->() const;
	explicit operator bool() const;

	T* get() const;
	T* release();
	void reset(T* p = nullptr);
	void swap(UniquePtr<T>& other);
};

template <class T>
UniquePtr<T>::UniquePtr(T* p) : ptr(p)
{
}

template <class T>
UniquePtr<T>::UniquePtr(UniquePtr<T>&& other) : ptr(other.ptr)
{
	other.ptr = nullptr;
}

template <class T>
UniquePtr<T>::~UniquePtr()
{
	delete this->ptr;
}

template <class T>
UniquePtr<T>& UniquePtr<T>::operator=(UniquePtr<T>&& other)
{
	if (this != &other)
	{
		delete this->ptr;
		this->ptr = other.ptr;
		other.ptr = nullptr;
	}
	return *this;
}

template <class T>
T& UniquePtr<T>::operator*() const
{
	return *this->ptr;
}

template <class T>
T* UniquePtr<T>::operator->() const
{
	return this->ptr;
}

template <class T>
UniquePtr<T>::operator bool() const
{
	return this->ptr != nullptr;
}

template <class T>
T* UniquePtr<T>::get() const
{
	return this->ptr;
}

template <class T>
T* UniquePtr<T>::release()
{
	T* temp = this->ptr;
	this->ptr = nullptr;
	return temp;
}

template <class T>
void UniquePtr<T>::reset(T* p)
{
	if (this->ptr != p)
	{
		delete this->ptr;
		this->ptr = p;
	}
}

template <class T>
void UniquePtr<T>::swap(UniquePtr<T>& other)
{
	T* temp = this->ptr;
	this->ptr = other.ptr;
	other.ptr = temp;
}
