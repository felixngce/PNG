#pragma once

#include <memory>
#include <unordered_map>
#include <vector>
#include <typeindex>
#include <iostream>

namespace png {
	enum class assetsEnumType{
		kAssets1,
		kAssets2
	};

	typedef std::size_t assetsIDType;
	
	class assetsBaseType {
	public:
		~assetsBaseType() = default;
		virtual void setID(assetsIDType) final;
		virtual const assetsIDType& getID() final;
		virtual std::type_index getType() const = 0;
	private:
		assetsIDType assetsID;
	};

	template <typename T>
	class assetsType : public assetsBaseType{
	public:
		std::type_index getType() const override {
			return typeid(T);
		}
	private:
		std::unordered_map<std::string, T> dataArray;
	};
	
	class assetsManagerType {
	public:
		void init();

		template<typename T>
		void createAssetsType() {
			std::unique_ptr<T> assetsPointer = std::make_unique<T>();
			std::size_t ID = this->assetsTypeArray.size();
			assetsPointer->setID(ID);
			this->assetsTypeArray.push_back(std::move(assetsPointer));
			return;
		}

		template<typename T>
		const assetsIDType& getID() {
			for (std::unique_ptr<assetsBaseType>& assetsArray : assetsTypeArray) {
				if (assetsArray->getType() == typeid(T)) {
					return assetsArray->getID();
				}
			}
			std::cerr << "No component found " << ".Function: " << __FUNCSIG__ << std::endl;
			return 0;
		}

		template <typename T>
		const T& getAsset(std::string) {
			assetsIDType assetsID = this->getID();
		}

		void terminate();
	private:
		std::vector<std::unique_ptr<assetsBaseType>> assetsTypeArray;
	};

}