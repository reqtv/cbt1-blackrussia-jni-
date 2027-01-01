// by reqtv & larevisegod
#include "offsets.h"
#include "xorstr.h"

std::vector<COffset::stOffset> COffset::m_offsets;

void COffset::Initialise()
{
	
	Add(xorstr("CNetGame::ProcessNetwork"), 0x2FB6C40, eArchType::ARM64);
	Add(xorstr("CNetGame::Packet_TurnLightsSync"), 0x2FD45C0, eArchType::ARM64);
	Add(xorstr("CNetGame::Packet_GUI"), 0x2FD4EC8, eArchType::ARM64);
	Add(xorstr("Gui::DeliverNetworkUiEvents"), 0x0, eArchType::ARM64);
	Add(xorstr("CNetGame::Packet_TrailerSync"), 0x2FB8754, eArchType::ARM64);
	Add(xorstr("CNetGame::m_pRakClient"), 0xBBC1C10, eArchType::ARM64);
	Add(xorstr("CNetGame::m_iGameState"), 0xBBC1C18, eArchType::ARM64);
	Add(xorstr("CNetGame::m_pPlayerPool"), 0xBBC1C20, eArchType::ARM64);
	Add(xorstr("Native::GetPlayerAt"), 0x3085BBC, eArchType::ARM64);
	Add(xorstr("Native::GetPlayerWithLocal"), 0x3085C28, eArchType::ARM64);
	Add(xorstr("Native::StoreOnFoot"), 0x319C1D8, eArchType::ARM64);
	Add(xorstr("Native::StoreInCar"), 0x319F224, eArchType::ARM64);
	Add(xorstr("Native::StorePassenger"), 0x31A060C, eArchType::ARM64);
	Add(xorstr("Native::StoreAim"), 0x319C110, eArchType::ARM64);
	Add(xorstr("Native::StoreBullet"), 0x319FD00, eArchType::ARM64);
	Add(xorstr("Native::StoreUnoccupied"), 0x31A07D8, eArchType::ARM64);
	Add(xorstr("CNetGame::m_pVehiclePool"), 0xBBC1C28, eArchType::ARM64);
	Add(xorstr("CNetGame::m_pTextDrawPool"), 0x0, eArchType::ARM64);
	Add(xorstr("CNetVehiclePool::New"), 0x2BAAF4C, eArchType::ARM64);
	Add(xorstr("CChat::AddDebugMessage"), 0xCEF9A4, eArchType::ARM64);
	Add(xorstr("Native::ApplyPlayerAnimation"), 0x31272BC, eArchType::ARM64);
	Add(xorstr("Native::ClearPlayerAnimations"), 0x31278EC, eArchType::ARM64);
	Add(xorstr("RakClient::Connect"), 0x7DF301C, eArchType::ARM64);
	Add(xorstr("RakClient::Send"), 0x7DF3324, eArchType::ARM64);
	Add(xorstr("RakClient::RPC"), 0x7DF3A44, eArchType::ARM64);
	Add(xorstr("RakClientInterface::Connect"), 0x7DF30BC, eArchType::ARM64);
	Add(xorstr("RakClientInterface::Send"), 0x7DF338C, eArchType::ARM64);
	Add(xorstr("RakClientInterface::RPC"), 0x7DF3AB4, eArchType::ARM64);
	Add(xorstr("RakClient::IsConnected"), 0x7DF36A0, eArchType::ARM64);
	Add(xorstr("RakClientInterface::IsConnected"), 0x7DF36BC, eArchType::ARM64);
	Add(xorstr("ServerItem::FromJson"), 0x145BAC8, eArchType::ARM64);
	Add(xorstr("Debug::ShowCoords"), 0x0, eArchType::ARM64);
	Add(xorstr("CHudControls::SetPressed"), 0x0, eArchType::ARM64);
	Add(xorstr("CWidgetButtonReloadGun::Update"), 0x0, eArchType::ARM64);
	Add(xorstr("CWeapon::NeedsReload"), 0x0, eArchType::ARM64);
	Add(xorstr("CWeapon::FinishReload"), 0x5CCFC5C, eArchType::ARM64);
	Add(xorstr("ProcessCollision1"), 0xB9ED90, eArchType::ARM64);
	Add(xorstr("ProcessCollision2"), 0xB9FA38, eArchType::ARM64);
	Add(xorstr("CWorld::ProcessCollisionSectorList"), 0xBA0930, eArchType::ARM64);
	Add(xorstr("CCam::StopCamera"), 0xBB3C8C, eArchType::ARM64);
	Add(xorstr("CModelInfo::GetModelInfo"), 0xBC16A8, eArchType::ARM64);
	Add(xorstr("CPed::GetBonePosition"), 0xBC1F44, eArchType::ARM64);
	Add(xorstr("CTimeCycle::SetTimeOfDay"), 0xBDCC4C, eArchType::ARM64);
	Add(xorstr("CGame::Process"), 0x2FB67C8, eArchType::ARM64);
	Add(xorstr("CPad::GetPad"), 0xC1DC44, eArchType::ARM64);
	Add(xorstr("GetPedWalkUD_vs_BBF210"), 0xC20BFC, eArchType::ARM64);
	Add(xorstr("CPad::GetPedWalkLR"), 0xC20BFC, eArchType::ARM64);
	Add(xorstr("CPad::GetPedWalkUD"), 0xC20BFC, eArchType::ARM64);
	Add(xorstr("CVehiclePool::FindPlayerVehicle"), 0xC26E58, eArchType::ARM64);
	Add(xorstr("CPlayerPool::FindPlayerPed"), 0xC273F0, eArchType::ARM64);
	Add(xorstr("CStreaming::GetStreaming"), 0xC36E3C, eArchType::ARM64);
	Add(xorstr("CStreaming::RequestModel"), 0xC38580, eArchType::ARM64);
	Add(xorstr("CStreaming::LoadAllModels"), 0xC408A0, eArchType::ARM64);
	Add(xorstr("CWorld::ProcessLineOfSight"), 0xC4C99C, eArchType::ARM64);
	Add(xorstr("CWorld::GetGroundZ"), 0xC530E0, eArchType::ARM64);
	Add(xorstr("CEntity::Render"), 0xC6B258, eArchType::ARM64);
	Add(xorstr("CChat::Process"), 0xC87D6C, eArchType::ARM64);
	Add(xorstr("CChat::AddMessage"), 0xCEF9A4, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_keyboardHelper_SoftwareKeyboardBridge_nativeOnKeyUp"), 0xD6D574, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_keyboardHelper_SoftwareKeyboardBridge_nativeOnKeyDown"), 0xD6D630, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_keyboardHelper_SoftwareKeyboardBridge_nativeCommitText"), 0xD6D6EC, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_keyboardHelper_SoftwareKeyboardBridge_nativeOnSetVisible"), 0xD6DA64, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_keyboardHelper_SoftwareKeyboardBridge_nativeOnKeyboardSizeChanged"), 0xD6DB28, eArchType::ARM64);
	Add(xorstr("CRadar::SetWaypoint"), 0x12CC568, eArchType::ARM64);
	Add(xorstr("CloudsUniform"), 0xBA5C6C, eArchType::ARM64);
	Add(xorstr("CEntity::UpdateMatrix"), 0x1747710, eArchType::ARM64);
	Add(xorstr("CLocalPlayer::GetPlayerVehicle"), 0x176F0E0, eArchType::ARM64);
	Add(xorstr("CLocalPlayer::Spawn"), 0x176F598, eArchType::ARM64);
	Add(xorstr("CLocalPlayer::SendInCarSyncData"), 0x1770198, eArchType::ARM64);
	Add(xorstr("CLocalPlayer::SendOnFootSyncData"), 0x1773320, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_getPlayerId"), 0x5A601F8, eArchType::ARM64);
	Add(xorstr("CNetGameUpdate"), 0x177A608, eArchType::ARM64);
	Add(xorstr("CNetGame::ConnectionSucceeded"), 0x177DE1C, eArchType::ARM64);
	Add(xorstr("PickupPoolNew_NEW"), 0x1796608, eArchType::ARM64);
	Add(xorstr("CPlayerPool::DeletePlayer"), 0x1797240, eArchType::ARM64);
	Add(xorstr("CNetGame::GetLocalPlayer"), 0x1795774, eArchType::ARM64);
	Add(xorstr("CPlayerPool::GetAtPlayer"), 0x3085BBC, eArchType::ARM64);
	Add(xorstr("CPlayerPool::Process"), 0x1797964, eArchType::ARM64);
	Add(xorstr("CNetGame::DialogRPC"), 0xC140EC, eArchType::ARM64);
	Add(xorstr("CVehiclePool::DeleteVehicle"), 0x17C919C, eArchType::ARM64);
	Add(xorstr("CVehiclePool::GetAtVehicle"), 0x17C9998, eArchType::ARM64);
	Add(xorstr("CVehiclePool::CreateVehicle"), 0x2BAAF4C, eArchType::ARM64);
	Add(xorstr("CVehiclePool::Process"), 0x17CA56C, eArchType::ARM64);
	Add(xorstr("CPed::ProcessBuoyancy"), 0x17FA394, eArchType::ARM64);
	Add(xorstr("CPed::SetModelIndex"), 0x17FD5D4, eArchType::ARM64);
	Add(xorstr("CPed::SetAmmo"), 0x18078B8, eArchType::ARM64);
	Add(xorstr("CPed::EnterVehicle"), 0x180C428, eArchType::ARM64);
	Add(xorstr("CPed::ProcessTurn"), 0x180CA54, eArchType::ARM64);
	Add(xorstr("CPed::Teleport"), 0x180CBB0, eArchType::ARM64);
	Add(xorstr("CPed::InflictDamage"), 0x1829BA0, eArchType::ARM64);
	Add(xorstr("CPlayerPool::GetPlayerInfo"), 0x1834B90, eArchType::ARM64);
	Add(xorstr("CWeaponManager::FindSlotForWeapon"), 0x183F08C, eArchType::ARM64);
	Add(xorstr("CWeaponManager::GiveWeapon"), 0x183F3B8, eArchType::ARM64);
	Add(xorstr("CWeaponManager::GetWeaponBySlot"), 0x183FE74, eArchType::ARM64);
	Add(xorstr("CWeaponManager::SetActiveWeaponSlot"), 0x1840240, eArchType::ARM64);
	Add(xorstr("CWeaponManager::FindSlotByWeaponId"), 0x18403AC, eArchType::ARM64);
	Add(xorstr("CWeaponManager::GiveWeaponInternal"), 0x18406AC, eArchType::ARM64);
	Add(xorstr("CCam::SetFov"), 0x186B95C, eArchType::ARM64);
	Add(xorstr("CMatrix::SetMatrix"), 0x18DC394, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_launcher_di_HelpshiftManager_nativeInit"), 0x37876BC, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_launcher_di_HelpshiftAuth_nativeRestoreSession"), 0x3788588, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_launcher_di_HelpshiftAuth_nativeCompleteIdentityOperation"), 0x37889B0, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_launcher_di_HelpshiftAuth_nativeRefreshUserHubCredentials"), 0x3788A08, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_launcher_di_HelpshiftAuth_nativePrepareIdentityForUserScopedContent"), 0x3788A3C, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_sendJsonData"), 0x378A248, eArchType::ARM64);
	Add(xorstr("JNILib::onJsonDataIncoming"), 0x1908AE0, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_getJsonFromArchive"), 0x5A60094, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_sendUpdateSystemCodedMessage"), 0x5A5F384, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_setInstallationId"), 0x5A5D474, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_resolveFeatureFlags"), 0x5A5D5F4, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_getAdditionDownloadPatchData"), 0x5A5EE5C, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_startUpdateFlow"), 0x5A5D808, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_isUpdateFlowStarted"), 0x5A5EE08, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_confirmUpdate"), 0x5A5EE20, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_declineUpdate"), 0x5A5EE24, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_cancelUpdateFlow"), 0x5A5EE28, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_retryUpdateFlow"), 0x5A5EE2C, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_restartUpdateFlow"), 0x5A5EE44, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_init"), 0x5A30894, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_cusForegroundChanged"), 0x5A5FF94, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_cusTelemetryNote"), 0x5A5FFA0, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_networkConnectionChanged"), 0x5A5FBF8, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_initFileLogger"), 0x5A5D470, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_getCurrentPatchVersion"), 0x5A5EF44, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_getTargetPatchVersion"), 0x5A5F02C, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_getCurrentCdnUrl"), 0x5A5F114, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_getCurrentRegionName"), 0x5A5F1FC, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_initRender"), 0x5A5F50C, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_orientationChanged"), 0x191E874, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_resize"), 0x5A5F514, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_setRenderState"), 0x5A5F524, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_step"), 0x5A5F518, eArchType::ARM64);
	Add(xorstr("JNI_OnLoad"), 0x801E7DC, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_multiTouchEvent"), 0x5A5F980, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_toggleDrawing2dStuff"), 0x191F170, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_toggleBloor"), 0x5A601F4, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_pauseEvent"), 0x5A5F51C, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_resumeEvent"), 0x5A5F520, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_onLowMemoryKillReported"), 0x5A5F528, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_getPlayerVehicleType"), 0x191F578, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_isX2"), 0x5A60238, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_requestPlayers"), 0x5A60324, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_setMutePlayer"), 0x5A60490, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_setDebugMenuVisible"), 0xB04AD0, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_setVolumePlayer"), 0x5A60494, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_getMutePlayer"), 0x5A60498, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_getVolumePlayer"), 0x5A604A0, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_isDonateAllowed"), 0x5A60248, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_sendChatMessage"), 0x5A604A8, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_removeLastCheckDateMarker"), 0x5A5F2D0, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_deliverNetworkEvents"), 0x5A5F984, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_onUrlConfigReceived"), 0x5A5FCB8, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_getBitmapFromAssetsAsync"), 0x5A60614, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_getFileFromAssetsAsync"), 0x5A60860, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_onFrameDecoded"), 0x5A60AAC, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNILib_onMediaOpened"), 0x5A60AC8, eArchType::ARM64);
	Add(xorstr("CAutomobile::ProcessBuoyancy"), 0x19C8FCC, eArchType::ARM64);
	Add(xorstr("CAutomobile::Teleport"), 0x19C9A74, eArchType::ARM64);
	Add(xorstr("CVehicle::ProcessDamage"), 0x19DAD78, eArchType::ARM64);
	Add(xorstr("CBike::ProcessBuoyancy"), 0x19DB1E0, eArchType::ARM64);
	Add(xorstr("CBike::Teleport"), 0x19C9A74, eArchType::ARM64);
	Add(xorstr("CBoat::Teleport"), 0x19C9A74, eArchType::ARM64);
	Add(xorstr("CVehicle::GetAppearance"), 0x1A03F64, eArchType::ARM64);
	Add(xorstr("CWeaponInfo::GetInfo"), 0x1A1F364, eArchType::ARM64);
	Add(xorstr("Connect"), 0x7DF301C, eArchType::ARM64);
	Add(xorstr("RakClient::Connect"), 0x7DF30BC, eArchType::ARM64);
	Add(xorstr("Disconnect"), 0xB76E84, eArchType::ARM64);
	Add(xorstr("RAK_DISCONNECT_OFFSET"), 0x1AE0C60, eArchType::ARM64);
	Add(xorstr("RakGetLastPing"), 0x1AE10DC, eArchType::ARM64);
	Add(xorstr("IsConnected"), 0x7DF36A0, eArchType::ARM64);
	Add(xorstr("RAK_ISCONNECTED_OFFSET"), 0x7DF36BC, eArchType::ARM64);
	Add(xorstr("TheCamera"), 0x2289CF0, eArchType::ARM64);
	Add(xorstr("CWeapon::ms_hitboxTable"), 0x2386B74, eArchType::ARM64);
	Add(xorstr("FovGlobal"), 0x2390AE4, eArchType::ARM64);
	Add(xorstr("RenderScale"), 0x2392BC8, eArchType::ARM64);
	Add(xorstr("ScriptObjectArrayBase"), 0x2531968, eArchType::ARM64);
	Add(xorstr("GameClockHours"), 0x257AE64, eArchType::ARM64);
	Add(xorstr("GameClockMinutes"), 0x257AE68, eArchType::ARM64);
	Add(xorstr("Version"), 0x257E700, eArchType::ARM64);
	Add(xorstr("MARKER_POS_X"), 0x31C5E28, eArchType::ARM64);
	Add(xorstr("MARKER_POS_Y"), 0x31C5E2C, eArchType::ARM64);
	Add(xorstr("MARKER_POS_Z"), 0x31C5E30, eArchType::ARM64);
	Add(xorstr("TimeMultiplier"), 0x3226D2C, eArchType::ARM64);
	Add(xorstr("CNETGAME_GLOBAL_PTR"), 0xBBC1C10, eArchType::ARM64);
	Add(xorstr("CPlayerPool_Global"), 0xBBC1C20, eArchType::ARM64);
	Add(xorstr("CVehiclePool_Global"), 0xBBC1C28, eArchType::ARM64);
	Add(xorstr("CPickupPool_Global"), 0x3719258, eArchType::ARM64);
	Add(xorstr("BigNametagsDistance"), 0x37193C0, eArchType::ARM64);
	Add(xorstr("C3dMarkersBase"), 0x37934D8, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNIConfig_nativeDestroy"), 0xB89584, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNIConfig_nativeIsValid"), 0xB89594, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNIConfig_nativeGetChild"), 0xB895B0, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNIConfig_nativeGetIntPacked"), 0xB89704, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNIConfig_nativeGetFloat"), 0xB897A8, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNIConfig_nativeGetString"), 0xB89860, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNIConfig_nativeSetInt"), 0xB899B4, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNIConfig_nativeSetFloat"), 0xB89A3C, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNIConfig_nativeSetString"), 0xB89AD8, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_core_JNIConfig_nativeGameSettings"), 0xB89CA4, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_GameRender_initGameRender"), 0x366B0F8, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_GameRender_nativeRequestRenderTexture"), 0x366B1D4, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_GameRender_nativeRequestRender"), 0x366B3E0, eArchType::ARM64);
	Add(xorstr("Java_com_blackhub_bronline_game_GameRender_nativeRequestRenderTexturePlate"), 0x366B560, eArchType::ARM64);
	Add(xorstr("extra1"), 0x18AF1A4, eArchType::ARM64);
	Add(xorstr("x11FC7B0"), 0x1834E28, eArchType::ARM64);
	Add(xorstr("SetFov_vs_17567F0"), 0x186B8C8, eArchType::ARM64);
	
		
	Add(xorstr("CNetGame::ProcessNetwork"), 0xDC8D31, eArchType::ARM);
	Add(xorstr("CNetGame::Packet_TurnLightsSync"), 0xDCCD0D, eArchType::ARM);
	Add(xorstr("CNetGame::Packet_GUI"), 0xDCCDB1, eArchType::ARM);
	Add(xorstr("CNetGame::Packet_TrailerSync"), 0xDCC615, eArchType::ARM);
	Add(xorstr("CNetGame::m_pRakClient"), 0x21EECB8, eArchType::ARM);
	Add(xorstr("CNetGame::m_iGameState"), 0x21EECBC, eArchType::ARM);
	Add(xorstr("CNetGame::m_pPlayerPool"), 0x21EECC0, eArchType::ARM);
	Add(xorstr("Native::GetPlayerAt"), 0xDDFB5B, eArchType::ARM);
	Add(xorstr("Native::StoreOnFoot"), 0xDFD9A1, eArchType::ARM);
	Add(xorstr("Native::StoreInCar"), 0xE00371, eArchType::ARM);
	Add(xorstr("Native::StorePassenger"), 0xE01575, eArchType::ARM);
	Add(xorstr("Native::StoreAim"), 0xDFD8F9, eArchType::ARM);
	Add(xorstr("Native::StoreBullet"), 0xE00D61, eArchType::ARM);
	Add(xorstr("Native::StoreUnoccupied"), 0xE016B5, eArchType::ARM);
	Add(xorstr("CNetGame::m_pVehiclePool"), 0x21EECC4, eArchType::ARM);
	Add(xorstr("CNetGame::m_pTextDrawPool"), 0x21EECD0, eArchType::ARM);
	Add(xorstr("CNetVehiclePool::New"), 0xE05DD1, eArchType::ARM);
	Add(xorstr("CChat::AddDebugMessage"), 0x5E56A9, eArchType::ARM);
	Add(xorstr("RakClient::Connect"), 0x103395D, eArchType::ARM);
	Add(xorstr("RakClient::Send"), 0x1033B99, eArchType::ARM);
	Add(xorstr("RakClient::RPC"), 0x10341D5, eArchType::ARM);
	Add(xorstr("RakClientInterface::Connect"), 0x10339C1, eArchType::ARM);
	Add(xorstr("RakClientInterface::Send"), 0x1033C01, eArchType::ARM);
	Add(xorstr("RakClientInterface::RPC"), 0x1034241, eArchType::ARM);
	Add(xorstr("RakClient::IsConnected"), 0x1033F85, eArchType::ARM);
	Add(xorstr("RakClientInterface::IsConnected"), 0x1033F97, eArchType::ARM);
	Add(xorstr("Debug::ShowCoords"), 0x15B4E8C, eArchType::ARM);
	Add(xorstr("CHudControls::SetPressed"), 0x9C8FCD, eArchType::ARM);
	Add(xorstr("CWidgetButtonReloadGun::Update"), 0xF3A46D, eArchType::ARM);
	Add(xorstr("CWeapon::NeedsReload"), 0xFAE079, eArchType::ARM);
	Add(xorstr("CWeapon::FinishReload"), 0xFAE141, eArchType::ARM);
}


void COffset::Add(const char* name, uintptr_t addr, eArchType arch)
{
	stOffset nOffset;
	nOffset.name = name;
	nOffset.addr = addr;
	nOffset.arch = arch;
	m_offsets.push_back(nOffset);
}

uintptr_t COffset::Get(const char* name)
{
	uintptr_t result = 0;
	for(int i = 0; i < m_offsets.size(); i++)
	{
#if defined(__aarch64__)
		if(m_offsets[i].arch == eArchType::ARM64)
#else
		if(m_offsets[i].arch == eArchType::ARM)
#endif
		{
		if(!strcasecmp(name, m_offsets[i].name.c_str()))
		{
			result = m_offsets[i].addr;
			break;
		}
		}
	}
	return result;
}