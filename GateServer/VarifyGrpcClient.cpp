#include "VarifyGrpcClient.h"
#include "ConfigMgr.h"

VarifyGrpcClient::VarifyGrpcClient() {
    auto& gCfgMgr = ConfigMgr::Inst();
    //ConfigMgr gCfgMgr;
    std::string host = gCfgMgr["VarifyServer"]["host"];
    std::string port = gCfgMgr["VarifyServer"]["port"];
    pool_.reset(new RPConPool(5, host, port));
}