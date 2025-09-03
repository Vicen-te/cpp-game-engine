
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <string>
#include <variant>
#include <map>
#include <variant>

namespace Engine
{
	namespace Messages
	{

		struct Message
		{

			using Parameter = std::variant< int, float, std::string >;// lista de tipos entre comas, habría que ver que ser quería

			// habría que ver si el valor se guarda referenciado por eso puede ser mejor variant que any
			// 										nombre       valor
			// using Parameters = std::map< std::string, Parameter >;
			// using Parameters = std::vector< Parameter >;

			std::string id;
			std::map< std::string, Parameter > parameters;
			//Parameter parameter;

		public:

			Message() = default;
			~Message() = default;

			bool exists(const std::string& key) const
			{
				if (parameters.find(key) == parameters.end())
					return false;
				return true;
			}

			template<typename T>
			void set(const std::string& key, const T& value)
			{
				parameters[key] = value;
			}

			template<typename T>
			const T& get(const std::string& key) const
			{
				// assert(!exists(key));
				return std::get<T>(parameters.find(key)->second);
			}

		};
	}

}
