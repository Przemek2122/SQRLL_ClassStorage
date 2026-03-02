// Created by https://www.linkedin.com/in/przemek2122/ 2020-2026

#pragma once

#include <string>
#include <typeinfo>

/** Do not use directly - Use FClassStorage instead */
template<typename TType, typename... TArgs>
class SQRLLClass
{
public:
	virtual ~SQRLLClass() = default;

	/** Create instance */
	virtual void* Allocate(TArgs... Args) const
	{
        return new TType(Args...);
    }

	[[nodiscard]] std::string GetClassName() const
	{
		return typeid(TType).name();
	}
};

/** Storage class for storing TClass */
template<typename TBaseClass, typename... TArgs>
class SQRLLClassStorage
{
	typedef SQRLLClass<TBaseClass, TArgs...> SQRLLClassTypeWithArgs;
	typedef SQRLLClassStorage<TBaseClass, TArgs...> TSelf;

public:
	/** Default - empty */
	SQRLLClassStorage()
		: StoredClass(nullptr)
		, bIsMoved(false)
	{
	}

	/** Set default value */
	template<typename TType>
	SQRLLClassStorage()
		: StoredClass(nullptr)
		, bIsMoved(false)
	{
		Set<TType>();
	}

	/** Copy */
	SQRLLClassStorage(const SQRLLClassStorage& ClassStorage)
		: StoredClass(nullptr)
		, bIsMoved(false)
	{
		PerformCopy(ClassStorage);
	}

	/** Move */
	SQRLLClassStorage(SQRLLClassStorage&& ClassStorage) noexcept
		: StoredClass(ClassStorage.StoredClass)
		, bIsMoved(false)
	{
		ClassStorage.bIsMoved = true;
	}

	virtual ~SQRLLClassStorage()
	{
		if (!bIsMoved)
		{
			delete StoredClass;
		}
	}

	/** @Note: Assign to self will result in crash */
	SQRLLClassStorage& operator=(const SQRLLClassStorage& Other)
	{
		PerformCopy(Other);

		return *this;
	}

	/** Set stored class. */
	template<typename TType>
	void Set()
	{
		// Perform check for base class, it has to be child of TType
		static_assert(std::is_base_of_v<TBaseClass, TType>, "FClassStorage::Set given class does not inherit from TBaseClass (Class set as base in FClassStorage)");

		auto TempClass = new SQRLLClass<TType, TArgs...>();

		StoredClass = (SQRLLClassTypeWithArgs*)(TempClass);

		// Should never happen due to compile time static_assert on begin of the function
		// but just in case we do not want any kind of memory leak
		if (StoredClass == nullptr)
		{
			delete TempClass;
		}
	}

	/** Set stored class but inline. */
	template<typename TType>
	[[nodiscard]] TSelf& SetInline()
	{
		Set<TType>();

		return *this;
	}

	/**
	 * Function for actually creating class instance.
	 *
	 * @Note: If class is not set, it will use default BaseClass
	 * @Note: Will not be garbage collected any way so make sure to delete it after use!
	 */
	[[nodiscard]] TBaseClass* Allocate(TArgs... Args)
	{
		if (StoredClass == nullptr)
		{
			Set<TBaseClass>();
		}

		return static_cast<TBaseClass*>(StoredClass->Allocate(Args...));
	}

	/** @returns true if any type is in storage */
	[[nodiscard]] bool IsSet() const
	{
		return StoredClass != nullptr;
	}

	template<typename TType>
	[[nodiscard]] bool IsSame()
	{
		if (StoredClass == nullptr)
		{
			return false;
		}

		return (dynamic_cast<SQRLLClass<TType>*>(StoredClass) != nullptr);
	}

	[[nodiscard]] std::string GetClassName() const
	{
		if (StoredClass == nullptr)
		{
			return "nullptr";
		}

		return StoredClass->GetClassName();
	}

	void Reset()
	{
		StoredClass = nullptr;
	}

protected:
	void PerformCopy(const SQRLLClassStorage& Other)
	{
		if (Other.StoredClass != nullptr)
		{
			// Make copy
			StoredClass = static_cast<SQRLLClassTypeWithArgs*>(malloc(sizeof(Other.StoredClass)));
			memcpy(StoredClass, Other.StoredClass, sizeof(Other.StoredClass));
		}
		else
		{
			StoredClass = nullptr;
		}
	}

protected:
	SQRLLClassTypeWithArgs* StoredClass;
	bool bIsMoved;

};

/** Sample */
/*
template<typename TBaseClass, typename... TArgs>
class SQRLLEntityClassStorage : public SQRLLClassStorage<TBaseClass, SomeExampleClass*, TArgs...>
{
};
*/