#include "ConfigMgr.h"
#include "const.h"
#include <Windows.h>
#include <fstream>
#include <set>
#include <sstream>
#include <vector>

namespace {

boost::filesystem::path GetExeDir() {
	char exe_path[MAX_PATH] = { 0 };
	DWORD len = GetModuleFileNameA(nullptr, exe_path, MAX_PATH);
	if (len == 0 || len == MAX_PATH) {
		return boost::filesystem::path();
	}
	return boost::filesystem::path(std::string(exe_path, len)).parent_path();
}

boost::filesystem::path FindConfigPath() {
	std::vector<boost::filesystem::path> roots;
	roots.push_back(boost::filesystem::current_path());

	auto exe_dir = GetExeDir();
	if (!exe_dir.empty()) {
		roots.push_back(exe_dir);
	}

	std::set<std::string> visited;
	for (const auto& root : roots) {
		auto dir = root;
		for (int i = 0; i < 8 && !dir.empty(); ++i) {
			auto key = dir.string();
			if (!visited.insert(key).second) {
				dir = dir.parent_path();
				continue;
			}

			auto candidate = dir / "config.ini";
			if (boost::filesystem::exists(candidate) && boost::filesystem::is_regular_file(candidate)) {
				return candidate;
			}
			dir = dir.parent_path();
		}
	}

	return boost::filesystem::path();
}

}

// ConfigMgr ���캯������ʼ�����ù����������ļ��м�������
ConfigMgr::ConfigMgr() {
	auto config_path = FindConfigPath();
	if (config_path.empty()) {
		std::cerr << "ConfigMgr: cannot find config.ini. cwd="
			<< boost::filesystem::current_path() << std::endl;
		return;
	}

	std::cout << "Config path: " << config_path << std::endl;

	// �����������������ڴ洢 INI �ļ�������
	boost::property_tree::ptree pt;

	try {
		std::ifstream ifs(config_path.string(), std::ios::binary);
		if (!ifs.is_open()) {
			std::cerr << "ConfigMgr: open config.ini failed: " << config_path << std::endl;
			return;
		}

		std::string content((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
		if (content.size() >= 3 &&
			static_cast<unsigned char>(content[0]) == 0xEF &&
			static_cast<unsigned char>(content[1]) == 0xBB &&
			static_cast<unsigned char>(content[2]) == 0xBF) {
			content.erase(0, 3);
		}

		std::istringstream iss(content);
		// ʹ�� Boost.PropertyTree ��ȡ INI �ļ�����������������
		boost::property_tree::read_ini(iss, pt);
	}
	catch (const boost::property_tree::ini_parser::ini_parser_error& e) {
		std::cerr << "ConfigMgr: parse config.ini failed: " << e.what() << std::endl;
		return;
	}
	catch (const std::exception& e) {
		std::cerr << "ConfigMgr: read config.ini failed: " << e.what() << std::endl;
		return;
	}

	// �������������������е����� section���Σ�
	for (const auto& section_pair : pt) {
		// ��ȡ section ������
		const std::string& section_name = section_pair.first;
		// ��ȡ�� section �µ�������������
		const boost::property_tree::ptree& section_tree = section_pair.second;

		// ����һ�� map��������ʱ�洢��ǰ section �µ� key-value����ֵ�ԣ�  
		std::map<std::string, std::string> section_config;
		
		// ������ǰ section �µ����� key-value ��  
		for (const auto& key_value_pair : section_tree) {
			// ��ȡ����
			const std::string& key = key_value_pair.first;
			// ��ȡ��Ӧ��ֵ����ת��Ϊ�ַ�������
			const std::string& value = key_value_pair.second.get_value<std::string>();
			// ����ֵ�Դ�����ʱ map ��
			section_config[key] = value;
		}
		
		// ����һ�� SectionInfo �ṹ��/�������������Щ����
		SectionInfo sectionInfo;
		sectionInfo._section_datas = section_config;
		
		// ����װ�õ� section ���󱣴浽��Ա���� _config_map �У��� section ����Ϊ��
		_config_map[section_name] = sectionInfo;
	}

	// ��������� _config_map �����е� section �� key-value �ԣ�������֤��ȡ���
	for (const auto& section_entry : _config_map) {
		// ��ȡ section ����
		const std::string& section_name = section_entry.first;
		// ��ȡ��Ӧ����������
		SectionInfo section_config = section_entry.second;
		
		// ��ӡ section ��ͷ�������� [SectionName]
		std::cout << "[" << section_name << "]" << std::endl;
		
		// ������ӡ��ǰ section �µ��������Ժ�ֵ
		for (const auto& key_value_pair : section_config._section_datas) {
			std::cout << key_value_pair.first << "=" << key_value_pair.second << std::endl;
		}
	}
}

