#include "Modules/ModuleManager.h"
class FGoNorthImporterModule : public IModuleInterface
{
public:
	virtual void StartupModule() override {}
	virtual void ShutdownModule() override {}
};
IMPLEMENT_MODULE(FGoNorthImporterModule, GoNorthImporterEditor)
