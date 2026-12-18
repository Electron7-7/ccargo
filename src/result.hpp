#ifndef CCARGO_RESULT_H
#define CCARGO_RESULT_H

#include "logger.hpp"

template<typename T> requires (not std::same_as<T, Error>)
struct Result
{
	constexpr Result() noexcept = default;

	Result(T const& inData, Error inErr = OK) noexcept:
	_result{inErr}, _data{new T{inData}} {}

	constexpr Result(Error inErr) noexcept
	{
		if(std::is_default_constructible_v<T>)
			{ _data = new T{}; }

		if(inErr == OK)
		{
			Logger::log("`constexpr Result(Error inErr) noexcept` should only be used with Error values that are not `OK`. Setting to `FAILED`", Logger::WARNING);
			inErr = FAILED;
		}
		_result = inErr;
	}

	~Result() { if(_data) { delete _data; } }

	const T& cdata() const { return *_data; }
	T& data() { return *_data; }
	Error result() const { return _result; }

	constexpr bool is_ok() const noexcept
	{ return _result == OK; }

	constexpr bool operator==(Error inErr) const
	{ return _result == inErr; }

	constexpr bool operator!=(Error inErr) const
	{ return _result != inErr; }

	constexpr bool operator==(T const& inData) const
	{ return *_data == inData; }

	constexpr bool operator!=(T const& inData) const
	{ return *_data != inData; }

private:
	Error _result{FAILED};
	T* _data{nullptr};
};

#endif // CCARGO_RESULT_H