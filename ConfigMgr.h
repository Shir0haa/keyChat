#pragma once

#include "const.h"
#include <map>
#include <string>

/**
 * @brief 存储配置节点(Section)信息的结构体
 * 
 * 对应 ini 文件中的一个特定的节（Section），包含该节下所有的键值对数据。
 */
struct SectionInfo {
	// @brief 默认构造函数
	SectionInfo() {}
	
	// @brief 析构函数，清空该节点下的所有数据
	~SectionInfo() {
		_section_datas.clear();
	}

	// @brief 拷贝构造函数
	// @param src 要拷贝的源对象
	SectionInfo(const SectionInfo& src) {
		_section_datas = src._section_datas;
	}

	// @brief 赋值运算符重载
	// @param src 要赋值的源对象
	// @return 返回当前对象的引用
	SectionInfo& operator = (const SectionInfo& src) {
		if (&src == this) {
			return *this;
		}

		this->_section_datas = src._section_datas;
		return *this;
	}

	// @brief 存储当前 Section 下所有 key-value 键值对数据的 map
	std::map<std::string, std::string> _section_datas;
	
	// @brief 下标运算符重载，通过键(key)获取对应的值(value)
	// @param key 键名
	// @return 如果找到该键，则返回对应的值字符串；如果未找到，则返回空字符串
	std::string operator[](const std::string& key) {
		if (_section_datas.find(key) == _section_datas.end()) {
			return "";
		}
		return _section_datas[key];
	}
};

/**
 * @brief 全局配置管理器类 (单例模式)
 * 
 * 用于加载和管理整个 ini 配置文件的内容，按节(Section)存储各项配置数据。
 */
class ConfigMgr
{
public:
	// @brief 析构函数，清空所有配置数据
	~ConfigMgr() {
		_config_map.clear();
	}

	// @brief 下标运算符重载，通过节(Section)名称获取对应的节点信息
	// @param section 节(Section)的名称
	// @return 返回对应的 SectionInfo 对象；如果未找到，则返回一个空的 SectionInfo 对象
	SectionInfo operator[](const std::string& section) {
		if (_config_map.find(section) == _config_map.end()) {
			return SectionInfo();
		}
		return _config_map[section];
	}

	// @brief 赋值运算符重载
	// @param src 要赋值的源对象
	// @return 返回当前对象的引用
	ConfigMgr& operator=(const ConfigMgr& src) {
		if (&src == this) {
			return *this;
		}

		this->_config_map = src._config_map;
		return *this;
	}

	// @brief 拷贝构造函数
	// @param src 要拷贝的源对象
	ConfigMgr(const ConfigMgr& src) {
		this->_config_map = src._config_map;
	}

	// @brief 获取配置管理器的单例实例
	// @return 返回 ConfigMgr 的静态全局引用
	static ConfigMgr& Inst() {
		static ConfigMgr cfg_mgr;
		return cfg_mgr;
	}

	// @brief 默认构造函数
	ConfigMgr();

private:
	// @brief 存储所有 Section 节点及其对应数据的 map 结构
	std::map<std::string, SectionInfo> _config_map;
};