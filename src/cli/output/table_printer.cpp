#include "cli/output/table_printer.h"
#include <iostream>
#include <iomanip>
#include <string>

namespace filescope
{

	std::string compress_path(const std::string& path)
	{
		if (path.length() <= 35) return path;

		std::string start = path.substr(0, 10);
		std::string end = path.substr(path.length() - 20);
		return start + "..." + end;
	}

	void print_table(const std::vector<FileReport>& reports)
	{
		std::cout << std::left
			<< std::setw(35) << "Path"
			<< std::setw(12) << "Size"
			<< std::setw(10) << "Format"
			<< std::setw(8) << "Arch"
			<< std::setw(10) << "Entropy"
			<< std::setw(12) << "Hash"
			<< "Warnings\n";

		std::cout << std::string(100, '-') << "\n";

		for (const auto& r : reports)
		{
			std::string path = compress_path(r.path.string());

			std::string arch = "-";
			std::string entropy = "-";
			std::string hash = "-";

			for (const auto& a : r.analyses) 
			{
				if (a.analyzer_name == "pe" || a.analyzer_name == "elf") 
				{
					auto it = a.metadata.find("arch");
					if (it != a.metadata.end()) arch = it->second;
				}
				if (a.analyzer_name == "entropy") 
				{
					auto it = a.metadata.find("entropy");
					if (it != a.metadata.end()) entropy = it->second;
				}
				if (a.analyzer_name == "hash") 
				{
					auto it = a.metadata.find("sha256");
					if (it != a.metadata.end()) hash = it->second.substr(0, 8); 
				}
			}

			std::cout << std::left
				<< std::setw(35) << path
				<< std::setw(12) << r.size
				<< std::setw(10) << (r.format.empty() ? "unknown" : r.format)
				<< std::setw(8) << arch
				<< std::setw(10) << entropy
				<< std::setw(12) << hash;

			if (!r.warnings.empty()) 
			{
				for (size_t i = 0; i < r.warnings.size(); ++i) 
				{
					if (i > 0) std::cout << "; ";
					std::cout << r.warnings[i];
				}
			}
			else 
			{
				std::cout << "-";
			}
			std::cout << "\n";
		}
	}

}