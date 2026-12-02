#include "daemon.h"
#include <nlohmann/json.hpp>

#include "core/FileBuffer.h"
#include "core/AnalyzerRegistry.h"
#include "core/builtin_analyzers.h"

namespace filescope
{
	std::string analyze_file_json(const std::string& filepath)
	{
		try
		{
			FileBuffer buffer(filepath);

			AnalyzerRegistry reg;
			register_builtin_analyzers(reg);

			nlohmann::json result;
			result["path"] = filepath;
			result["size"] = buffer.size();
			result["format"] = "unknown"; 

			nlohmann::json metadata = nlohmann::json::object();
			nlohmann::json warnings = nlohmann::json::array();

			auto analyzers = reg.create_applicable(buffer.bytes());
			for (const auto& analyzer : analyzers)
			{
				auto res = analyzer->analyze(buffer.bytes());

				if (!res.format.empty())
				{
					result["format"] = res.format;
				}

				for (const auto& [key, value] : res.metadata)
				{
					metadata[key] = value; 
				}

				for (const auto& warning : res.warnings) 
				{
					warnings.push_back(warning);
				}
			}

			result["metadata"] = metadata;
			result["warnings"] = warnings;

			return result.dump(2); 
		}
		catch (const std::exception& e)
		{
			nlohmann::json err;
			err["error"] = e.what();
			err["path"] = filepath;
			return err.dump(); 
		}
	}
}