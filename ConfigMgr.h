#pragma once

#include "const.h"
#include <map>
#include <string>

/**
 * @brief �洢���ý���Ϣ�Ľṹ��
 * 
 * ���� ini �ļ������������ļ����ض��Σ�Section���ļ�ֵ�����ݡ�
 */
struct SectionInfo {
	// @brief Ĭ�Ϲ��캯��
	SectionInfo() {}
	
	// @brief ��������������������ݼ���
	~SectionInfo() {
		_section_datas.clear();
	}

	// @brief �������캯��
	// @param src Ҫ������Դ����
	SectionInfo(const SectionInfo& src) {
		_section_datas = src._section_datas;
	}

	// @brief ������ֵ�����
	// @param src Ҫ��ֵ��Դ����
	// @return ���ص�ǰ���������
	SectionInfo& operator = (const SectionInfo& src) {
		if (&src == this) {
			return *this;
		}

		this->_section_datas = src._section_datas;
		return *this; // ������ȱʧ�ķ���ֵ
	}

	// @brief �洢��ֵ�����Ե������ֵ�
	std::map<std::string, std::string> _section_datas;
	
	// @brief �����±������������ͨ��������ȡ��Ӧ��ֵ
	// @param key ����
	// @return ������ҵ��ü������ض�Ӧ��ֵ�ַ��������δ�ҵ����򷵻ؿ��ַ���
	std::string  operator[](const std::string& key) {
		if (_section_datas.find(key) == _section_datas.end()) {
			return "";
		}
		// �����������һЩ�߽���  
		return _section_datas[key];
	}
};

/**
 * @brief ���ù�������
 * 
 * ���� ini �ļ����������ýڣ�Section�������Ӧ�����ݡ�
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
		return *this;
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

	// �洢section��key-value�Ե�map  
	std::map<std::string, SectionInfo> _config_map;
};











//class ConfigMgr
//{
//public:
//	// @brief �����������������������
//	~ConfigMgr() {
//		_config_map.clear();
//	}
//
//	// @brief �����±������������ͨ��������ȡ��Ӧ�����ý���Ϣ
//	// @param section ��(Section)��
//	// @return ������ҵ��ýڣ����ض�Ӧ�� SectionInfo �������δ�ҵ����򷵻ؿյ� SectionInfo ����
//	SectionInfo operator[](const std::string& section) {
//		if (_config_map.find(section) == _config_map.end()) {
//			return SectionInfo();
//		}
//		return _config_map[section];
//	}
//
//	// @brief ������ֵ�����
//	// @param src Ҫ��ֵ��Դ����
//	// @return ���ص�ǰ���������
//	ConfigMgr& operator=(const ConfigMgr& src) = delete;
//
//	// @brief �������캯��
//	// @param src Ҫ������Դ����
//	ConfigMgr(const ConfigMgr& src) = delete;
//
//	// @brief ��ֹ�ƶ�����
//	ConfigMgr(ConfigMgr&&) = delete;
//
//	// @brief ��ֹ�ƶ���ֵ
//	ConfigMgr& operator=(ConfigMgr&&) = delete;
//
//	// @brief ��ȡ����ʵ��
//	// @return ���ص��� ConfigMgr ����
//	static ConfigMgr& Inst() {
//		static ConfigMgr cfg_mgr;
//		return cfg_mgr;
//	}
//private:
//	// @brief �洢 section �Ͷ�Ӧ key-value �Ե� map ���ݽṹ
//	std::map<std::string, SectionInfo> _config_map;
//
//	ConfigMgr();
//	
//};