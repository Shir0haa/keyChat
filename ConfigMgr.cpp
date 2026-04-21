#include "ConfigMgr.h"
#include "const.h"

// ConfigMgr 构造函数：初始化配置管理器并从文件中加载配置
ConfigMgr::ConfigMgr() {
	// 获取当前工作目录  
	boost::filesystem::path current_path = boost::filesystem::current_path();
	
	// 构建 config.ini 文件的完整路径  
	boost::filesystem::path config_path = current_path / "config.ini";
	
	// 在控制台输出配置文件的完整路径，用于调试
	std::cout << "Config path: " << config_path << std::endl;

	// 声明属性树对象，用于存储 INI 文件的内容  
	boost::property_tree::ptree pt;
	
	// 使用 Boost.PropertyTree 读取 INI 文件并解析到属性树中
	boost::property_tree::read_ini(config_path.string(), pt);

	// 遍历解析出的属性树中的所有 section（段）
	for (const auto& section_pair : pt) {
		// 获取 section 的名称
		const std::string& section_name = section_pair.first;
		// 获取该 section 下的所有配置项树
		const boost::property_tree::ptree& section_tree = section_pair.second;

		// 声明一个 map，用于临时存储当前 section 下的 key-value（键值对）  
		std::map<std::string, std::string> section_config;
		
		// 遍历当前 section 下的所有 key-value 对  
		for (const auto& key_value_pair : section_tree) {
			// 获取键名
			const std::string& key = key_value_pair.first;
			// 获取对应的值，并转换为字符串类型
			const std::string& value = key_value_pair.second.get_value<std::string>();
			// 将键值对存入临时 map 中
			section_config[key] = value;
		}
		
		// 创建一个 SectionInfo 结构体/类对象来保存这些配置
		SectionInfo sectionInfo;
		sectionInfo._section_datas = section_config;
		
		// 将组装好的 section 对象保存到成员变量 _config_map 中，以 section 名称为键
		_config_map[section_name] = sectionInfo;
	}

	// 遍历并输出 _config_map 中所有的 section 和 key-value 对，用于验证读取结果
	for (const auto& section_entry : _config_map) {
		// 获取 section 名称
		const std::string& section_name = section_entry.first;
		// 获取对应的配置数据
		SectionInfo section_config = section_entry.second;
		
		// 打印 section 的头部，例如 [SectionName]
		std::cout << "[" << section_name << "]" << std::endl;
		
		// 遍历打印当前 section 下的所有属性和值
		for (const auto& key_value_pair : section_config._section_datas) {
			std::cout << key_value_pair.first << "=" << key_value_pair.second << std::endl;
		}
	}
}

