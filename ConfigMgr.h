#pragma once

#include "const.h"
#include <map>
#include <string>

/**
 * @brief 存储配置节信息的结构体
 * 
 * 管理 ini 文件或类似配置文件中特定段（Section）的键值对数据。
 */
struct SectionInfo {
	// @brief 默认构造函数
	SectionInfo() {}
	
	// @brief 析构函数，清空配置数据集合
	~SectionInfo() {
		_section_datas.clear();
	}

	// @brief 拷贝构造函数
	// @param src 要拷贝的源对象
	SectionInfo(const SectionInfo& src) {
		_section_datas = src._section_datas;
	}

	// @brief 拷贝赋值运算符
	// @param src 要赋值的源对象
	// @return 返回当前对象的引用
	SectionInfo& operator = (const SectionInfo& src) {
		if (&src == this) {
			return *this;
		}

		this->_section_datas = src._section_datas;
		return *this; // 添加了缺失的返回值
	}

	// @brief 存储键值对属性的数据字典
	std::map<std::string, std::string> _section_datas;
	
	// @brief 重载下标运算符，用于通过键名获取对应的值
	// @param key 键名
	// @return 如果查找到该键，返回对应的值字符串；如果未找到，则返回空字符串
	std::string  operator[](const std::string& key) {
		if (_section_datas.find(key) == _section_datas.end()) {
			return "";
		}
		// 这里可以添加一些边界检查  
		return _section_datas[key];
	}
};

/**
 * @brief 配置管理器类
 * 
 * 管理 ini 文件的所有配置节（Section）及其对应的数据。
 */
class ConfigMgr
{
public:
	~ConfigMgr() {
		_config_map.clear();
	}
	SectionInfo operator[](const std::string& section) {
		if (_config_map.find(section) == _config_map.end()) {
			return SectionInfo();
		}
		return _config_map[section];
	}


	ConfigMgr& operator=(const ConfigMgr& src) {
		if (&src == this) {
			return *this;
		}

		this->_config_map = src._config_map;
	};

	ConfigMgr(const ConfigMgr& src) {
		this->_config_map = src._config_map;
	}

	static ConfigMgr& Inst() {
		static ConfigMgr cfg_mgr;
		return cfg_mgr;
	}
	ConfigMgr();
private:

	// 存储section和key-value对的map  
	std::map<std::string, SectionInfo> _config_map;
};











//class ConfigMgr
//{
//public:
//	// @brief 析构函数，清空所有配置项
//	~ConfigMgr() {
//		_config_map.clear();
//	}
//
//	// @brief 重载下标运算符，用于通过节名获取对应的配置节信息
//	// @param section 节(Section)名
//	// @return 如果查找到该节，返回对应的 SectionInfo 对象；如果未找到，则返回空的 SectionInfo 对象
//	SectionInfo operator[](const std::string& section) {
//		if (_config_map.find(section) == _config_map.end()) {
//			return SectionInfo();
//		}
//		return _config_map[section];
//	}
//
//	// @brief 拷贝赋值运算符
//	// @param src 要赋值的源对象
//	// @return 返回当前对象的引用
//	ConfigMgr& operator=(const ConfigMgr& src) = delete;
//
//	// @brief 拷贝构造函数
//	// @param src 要拷贝的源对象
//	ConfigMgr(const ConfigMgr& src) = delete;
//
//	// @brief 禁止移动构造
//	ConfigMgr(ConfigMgr&&) = delete;
//
//	// @brief 禁止移动赋值
//	ConfigMgr& operator=(ConfigMgr&&) = delete;
//
//	// @brief 获取单例实例
//	// @return 返回单例 ConfigMgr 引用
//	static ConfigMgr& Inst() {
//		static ConfigMgr cfg_mgr;
//		return cfg_mgr;
//	}
//private:
//	// @brief 存储 section 和对应 key-value 对的 map 数据结构
//	std::map<std::string, SectionInfo> _config_map;
//
//	ConfigMgr();
//	
//};