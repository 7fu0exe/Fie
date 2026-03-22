#include "Interface.hpp"

#include <Cheat/Options.hpp>
#include <Cheat/Cheat.hpp>
#include <Cheat/ConfigSystem.hpp>
#include "Cheat/FivemSDK/Fivem.hpp"

inline Cheat::ConfigManager Condif;

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
namespace FrameWork
{
	void Interface::Initialize(HWND Window, HWND TargetWindow, ID3D11Device* Device, ID3D11DeviceContext* DeviceContext)
	{
		hWindow = Window;
		IDevice = Device;

		ImGui::CreateContext();
		ImGui_ImplWin32_Init(hWindow);
		ImGui_ImplDX11_Init(Device, DeviceContext);
	}

	void Interface::UpdateStyle()
	{
		ImGuiIO& io = ImGui::GetIO();
		ImGuiStyle* Style = &ImGui::GetStyle();
		Style->WindowRounding = 10;
		Style->WindowBorderSize = 2;
		Style->WindowPadding = ImVec2(10, 10);
		Style->WindowShadowSize = 0;
		Style->ScrollbarSize = 8;
		Style->ScrollbarRounding = 4;
		Style->PopupRounding = 8;

		Style->Colors[ImGuiCol_Text] = ImColor(240, 240, 240);
		Style->Colors[ImGuiCol_WindowBg] = ImColor(40, 40, 50);
		Style->Colors[ImGuiCol_Border] = ImColor(60, 60, 70);
		Style->Colors[ImGuiCol_Separator] = ImColor(50, 50, 60);
		Style->Colors[ImGuiCol_SeparatorActive] = ImColor(80, 80, 90);
		Style->Colors[ImGuiCol_SeparatorHovered] = ImColor(90, 90, 100);
		Style->Colors[ImGuiCol_ResizeGrip] = ImColor(70, 70, 80);
		Style->Colors[ImGuiCol_ResizeGripActive] = ImColor(150, 150, 255);
		Style->Colors[ImGuiCol_ResizeGripHovered] = ImColor(120, 120, 200);
		Style->Colors[ImGuiCol_PopupBg] = ImColor(30, 30, 40);
		Style->Colors[ImGuiCol_ScrollbarBg] = ImColor(50, 50, 70);
		Style->Colors[ImGuiCol_ScrollbarGrab] = ImColor(100, 100, 120);
		Style->Colors[ImGuiCol_ScrollbarGrabActive] = ImColor(150, 150, 255);
		Style->Colors[ImGuiCol_ScrollbarGrabHovered] = ImColor(130, 130, 150);
		Style->Colors[ImGuiCol_Button] = ImColor(60, 60, 70);
		Style->Colors[ImGuiCol_ButtonHovered] = ImColor(80, 80, 90);
		Style->Colors[ImGuiCol_ButtonActive] = ImColor(50, 50, 60);
		Style->Colors[ImGuiCol_FrameBg] = ImColor(40, 40, 50);
		Style->Colors[ImGuiCol_FrameBgHovered] = ImColor(50, 50, 60);
		Style->Colors[ImGuiCol_FrameBgActive] = ImColor(70, 70, 80);
		Style->Colors[ImGuiCol_TitleBg] = ImColor(30, 30, 40);
		Style->Colors[ImGuiCol_TitleBgActive] = ImColor(40, 40, 50);
		Style->Colors[ImGuiCol_TitleBgCollapsed] = ImColor(20, 20, 30);
		Style->Colors[ImGuiCol_CheckMark] = ImColor(240, 240, 240);
		Style->Colors[ImGuiCol_SliderGrab] = ImColor(60, 60, 70);
		Style->Colors[ImGuiCol_SliderGrabActive] = ImColor(150, 150, 255);
		Style->Colors[ImGuiCol_Tab] = ImColor(50, 50, 60);
		Style->Colors[ImGuiCol_TabHovered] = ImColor(70, 70, 80);
		Style->Colors[ImGuiCol_TabActive] = ImColor(100, 100, 120);

		Assets::Initialize(IDevice);
		Condif.Setup();
	}




	void Interface::AimbotTab()
	{
		ImGui::SetCursorPos(ImVec2(20, 20));
		ImGui::CustomChild(XorStr("Aimbot"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 220));
		{
			ImGui::Checkbox(XorStr("Enabled"), &g_Options.LegitBot.AimBot.Enabled);
			ImGui::KeyBind(XorStr("Key"), &g_Options.LegitBot.AimBot.KeyBind);
			ImGui::Checkbox(XorStr("Show Fov"), &g_Options.Misc.Screen.ShowAimbotFov);
			ImGui::Checkbox(XorStr("Target NPC"), &g_Options.LegitBot.AimBot.TargetNPC);
			ImGui::Checkbox(XorStr("Visible Check"), &g_Options.LegitBot.AimBot.VisibleCheck);
			ImGui::Combo(XorStr("HitBox"), &g_Options.LegitBot.AimBot.HitBox, XorStr("Head\0Neck\0Chest\0"));
			ImGui::SliderInt(XorStr("Fov"), &g_Options.LegitBot.AimBot.FOV, 0, 180, XorStr("%dpx"));
			ImGui::SliderInt(XorStr("Distance"), &g_Options.LegitBot.AimBot.MaxDistance, 0, 600, XorStr("%dm"));
			ImGui::SliderInt(XorStr("Smooth X"), &g_Options.LegitBot.AimBot.SmoothHorizontal, 0, 100, XorStr("%d%"));
			ImGui::SliderInt(XorStr("Smooth Y"), &g_Options.LegitBot.AimBot.SmoothVertical, 0, 100, XorStr("%d%"));
		}
		ImGui::EndCustomChild();

		ImGui::SetCursorPos(ImVec2(20, 20 + 220 + 20));
		ImGui::CustomChild(XorStr("Triggerbot"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 130));
		{
			ImGui::Checkbox(XorStr("Enabled"), &g_Options.LegitBot.Trigger.Enabled);
			ImGui::KeyBind(XorStr("Key"), &g_Options.LegitBot.Trigger.KeyBind);
			ImGui::Checkbox(XorStr("Shot NPC"), &g_Options.LegitBot.Trigger.ShotNPC);
			ImGui::Checkbox(XorStr("Visible Check"), &g_Options.LegitBot.Trigger.VisibleCheck);
			ImGui::SliderInt(XorStr("Distance"), &g_Options.LegitBot.Trigger.MaxDistance, 0, 600, XorStr("%dm"));
			ImGui::SliderInt(XorStr("Reaction Time"), &g_Options.LegitBot.Trigger.ReactionTime, 0, 300, XorStr("%dms"));
		}
		ImGui::EndCustomChild();


		ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 + 10, 20));
		ImGui::CustomChild(XorStr("Silent"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 370));
		{
			ImGui::Checkbox(XorStr("Enabled"), &g_Options.LegitBot.SilentAim.Enabled);
			ImGui::KeyBind(XorStr("Key"), &g_Options.LegitBot.SilentAim.KeyBind);
			ImGui::Checkbox(XorStr("Show Fov"), &g_Options.Misc.Screen.ShowSilentAimFov);
			ImGui::Checkbox(XorStr("Target NPC"), &g_Options.LegitBot.SilentAim.ShotNPC);
			ImGui::Checkbox(XorStr("Visible Check"), &g_Options.LegitBot.SilentAim.VisibleCheck);
			ImGui::Combo(XorStr("HitBox"), &g_Options.LegitBot.SilentAim.HitBox, XorStr("Head\0Neck\0Chest\0"));
			ImGui::SliderInt(XorStr("Fov"), &g_Options.LegitBot.SilentAim.Fov, 0, 180, XorStr("%dpx"));
			ImGui::SliderInt(XorStr("Distance"), &g_Options.LegitBot.SilentAim.MaxDistance, 0, 600, XorStr("%dm"));
		}
		ImGui::EndCustomChild();
	}

	void Interface::VisualsTab()
	{
		ImGui::SetCursorPos(ImVec2(20, 20));
		ImGui::CustomChild(XorStr("General"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 370));
		{
			ImGui::Checkbox(XorStr("Enabled"), &g_Options.Visuals.ESP.Players.Enabled);
			ImGui::SliderInt(XorStr("Render Distance"), &g_Options.Visuals.ESP.Players.RenderDistance, 0, 600, XorStr("%dm"));
			ImGui::Checkbox(XorStr("Draw LocalPlayer"), &g_Options.Visuals.ESP.Players.ShowLocalPlayer);
			ImGui::Checkbox(XorStr("Draw NPC"), &g_Options.Visuals.ESP.Players.ShowNPCs);
			ImGui::Checkbox(XorStr("Draw Animals"), &g_Options.Visuals.ESP.Players.ShowAnimals);
			ImGui::Checkbox(XorStr("Visible Only"), &g_Options.Visuals.ESP.Players.VisibleOnly);
		}
		ImGui::EndCustomChild();

		ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 + 10, 20));
		ImGui::CustomChild(XorStr("Options"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 370));
		{
			ImGui::Checkbox(XorStr("Box"), &g_Options.Visuals.ESP.Players.Box);
			ImGui::Checkbox(XorStr("Skeleton"), &g_Options.Visuals.ESP.Players.Skeleton);
			ImGui::Checkbox(XorStr("Name"), &g_Options.Visuals.ESP.Players.Name);
			ImGui::Checkbox(XorStr("Health Bar"), &g_Options.Visuals.ESP.Players.HealthBar);
			ImGui::Checkbox(XorStr("Armor Bar"), &g_Options.Visuals.ESP.Players.ArmorBar);
			ImGui::Checkbox(XorStr("Weapon Name"), &g_Options.Visuals.ESP.Players.WeaponName);
			ImGui::Checkbox(XorStr("Distance"), &g_Options.Visuals.ESP.Players.Distance);
			ImGui::Checkbox(XorStr("SnapLines"), &g_Options.Visuals.ESP.Players.SnapLines);
			ImGui::ColorEdit4(XorStr("Skeleton Color"), g_Options.Visuals.ESP.Players.SkeletonColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
			ImGui::ColorEdit4(XorStr("Name Color"), g_Options.Visuals.ESP.Players.NameColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
			ImGui::ColorEdit4(XorStr("Weapon Name Color"), g_Options.Visuals.ESP.Players.WeaponNameColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
			ImGui::ColorEdit4(XorStr("Distance Color"), g_Options.Visuals.ESP.Players.DistanceColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
			ImGui::ColorEdit4(XorStr("Snaplines Color"), g_Options.Visuals.ESP.Players.SnaplinesColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
		}
		ImGui::EndCustomChild();
	}

	void Interface::MiscellaneousTab()
	{
		ImGui::SetCursorPos(ImVec2(20, 20));
		ImGui::CustomChild(XorStr("LocalPlayer"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 300));
		{
			ImGui::Checkbox(XorStr("Godmode"), &g_Options.Misc.Exploits.LocalPlayer.God);
			ImGui::Checkbox(XorStr("SemiGod"), &g_Options.Misc.Exploits.LocalPlayer.SemiGod);
			ImGui::Checkbox(XorStr("Fastrun"), &g_Options.Misc.Exploits.LocalPlayer.fastrun);
			//ImGui::Checkbox(XorStr("Invisible"), &g_Options.Misc.Exploits.LocalPlayer.Invisible);
			//ImGui::Checkbox(XorStr("NoRagdoll"), &g_Options.Misc.Exploits.LocalPlayer.ragdoll);
			ImGui::Checkbox(XorStr("NoClip"), &g_Options.Misc.Exploits.LocalPlayer.Noclip);
			ImGui::SliderInt(XorStr("Speed"), &g_Options.Misc.Exploits.LocalPlayer.NoclipSpeed, 0, 100, XorStr("%dm/s"));
			ImGui::Checkbox(XorStr("Superjump"), &g_Options.Misc.Exploits.LocalPlayer.superjump);
			ImGui::Checkbox(XorStr("Beast Jump"), &g_Options.Misc.Exploits.LocalPlayer.beastjump);
			ImGui::Checkbox(XorStr("Explo Meele"), &g_Options.Misc.Exploits.LocalPlayer.explomeele);
			ImGui::Checkbox(XorStr("Vehicle Godmode"), &g_Options.Misc.Exploits.Vehicle.veh_gmode);
			ImGui::Checkbox(XorStr("Easy Handling"), &g_Options.Misc.Exploits.Vehicle.easy_handling);
			if (ImGui::Button(XorStr("Teleport To Waypoint")))
			{
				Cheat::Exploits::TeleportToWaypoint();
			}
			ImGui::SliderInt(XorStr("Health Ammout"), &g_Options.Misc.Exploits.LocalPlayer.health_ammount, 0, 400, XorStr("%dm/s"));
			if (ImGui::Button(XorStr("Set Health")))
			{
				g_Options.Misc.Exploits.LocalPlayer.Start_Health = true;
			}
		}
		ImGui::EndCustomChild();

		ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 + 10, 20));
		ImGui::CustomChild(XorStr("Weapon"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 300));
		{
			ImGui::Checkbox(XorStr("No Recoil"), &g_Options.Misc.Exploits.LocalPlayer.norecoil);
			ImGui::Checkbox(XorStr("No Spread"), &g_Options.Misc.Exploits.LocalPlayer.nospread);
			ImGui::Checkbox(XorStr("No Reload"), &g_Options.Misc.Exploits.LocalPlayer.noreload);
			ImGui::Checkbox(XorStr("Explo Ammo"), &g_Options.Misc.Exploits.LocalPlayer.exploammo);
			ImGui::Checkbox(XorStr("Fire Ammo"), &g_Options.Misc.Exploits.LocalPlayer.fireammo);
			ImGui::Checkbox(XorStr("Double Shoot"), &g_Options.Misc.Exploits.LocalPlayer.doubleshoot);
			ImGui::Checkbox(XorStr("DamageBoost"), &g_Options.Misc.Exploits.LocalPlayer.superdamage);
		}
		ImGui::EndCustomChild();
	}


	void Interface::VehiclesTab()
	{
		static ImGuiTextFilter mFilter;
		static Cheat::VehicleInfo SelectedVehicle = Cheat::VehicleInfo();

		if (SelectedVehicle.Vehicle->GetCoordinate().DistTo(Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos) > 600)
			SelectedVehicle = Cheat::VehicleInfo();

		ImGui::SetCursorPos(ImVec2(20, 20));
		ImGui::CustomChild(XorStr("Vehicle List"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 370));
		{
			mFilter.Draw(XorStr("Search"));
			if (ImGui::BeginListBox(XorStr("##VehList"), ImVec2(ImGui::GetWindowSize().x - 20, 270)))
			{
				if (Cheat::g_Fivem.GetLocalPlayerInfo().Ped)
				{
					for (Cheat::VehicleInfo Current : Cheat::g_Fivem.GetVehicleList())
					{
						if (mFilter.PassFilter(Current.Name.c_str()))
						{
							std::string Text = Current.Name + XorStr(" (") + std::to_string((int)(Current.Vehicle->GetCoordinate().DistTo(Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos))) + XorStr("m)");

							bool Selected = (Current.Vehicle == SelectedVehicle.Vehicle);

							if (ImGui::Selectable(Text.c_str(), &Selected))
							{
								SelectedVehicle = Current;
							}
						}
					}
				}
				ImGui::EndListBox();
			}
		}
		ImGui::EndCustomChild();

		ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 + 10, 20));
		ImGui::CustomChild(XorStr("Actions"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 120));
		{
			if (SelectedVehicle.iIndex != -1)
			{
				if (ImGui::Button(XorStr("Teleport to")))
				{
					Cheat::g_Fivem.TeleportObject((uintptr_t)Cheat::g_Fivem.GetLocalPlayerInfo().Ped,
						Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetNavigation(),
						Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetModelInfo(),
						SelectedVehicle.Vehicle->GetCoordinate(),
						SelectedVehicle.Vehicle->GetCoordinate(),
						true);
				}
				if (ImGui::Button(XorStr("Unlock door")))
				{
					SelectedVehicle.Vehicle->SetDoorLock(1);
				}
				if (ImGui::Button(XorStr("Lock door")))
				{
					SelectedVehicle.Vehicle->SetDoorLock(2);
				}
			}
			else
			{
				ImGui::Text(XorStr("Select a vehicle first!"));
			}
		}
		ImGui::EndCustomChild();

		ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 + 10, 20 + 120 + 20));
		ImGui::CustomChild(XorStr("Visuals"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 210));
		{
			ImGui::Checkbox(XorStr("Enabled"), &g_Options.Visuals.ESP.Vehicles.Enabled);
			ImGui::Checkbox(XorStr("Ignore Occupied"), &g_Options.Visuals.ESP.Vehicles.IgnoreOccupiedVehicles);
			ImGui::Checkbox(XorStr("Marker"), &g_Options.Visuals.ESP.Vehicles.Marker);
			ImGui::Checkbox(XorStr("Name"), &g_Options.Visuals.ESP.Vehicles.Name);
			ImGui::Checkbox(XorStr("Distance"), &g_Options.Visuals.ESP.Vehicles.Distance);
			ImGui::ColorEdit4(XorStr("Color"), g_Options.Visuals.ESP.Vehicles.Color, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
		}
		ImGui::EndCustomChild();
	}

	void Interface::PlayersTab()
	{
		static ImGuiTextFilter mFilter;
		static Cheat::Entity SelectedEntity = Cheat::Entity();

		if (SelectedEntity.Cordinates.DistTo(Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos) > 600)
			SelectedEntity = Cheat::Entity();

		ImGui::SetCursorPos(ImVec2(20, 20));
		ImGui::CustomChild(XorStr("Player List"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 370));
		{
			mFilter.Draw(XorStr("Search"));
			if (ImGui::BeginListBox(XorStr("##PlayerList"), ImVec2(ImGui::GetWindowSize().x - 20, 270)))
			{
				if (Cheat::g_Fivem.GetLocalPlayerInfo().Ped)
				{
					for (Cheat::Entity Current : Cheat::g_Fivem.GetEntitiyList())
					{
						if (Current.StaticInfo.bIsNPC || !Current.StaticInfo.Ped || Current.StaticInfo.bIsLocalPlayer)
							continue;

						if (mFilter.PassFilter(Current.StaticInfo.Name.c_str()))
						{
							ImGui::PushID(Current.StaticInfo.iIndex);
							{
								std::string Text = Current.StaticInfo.Name + XorStr(" (") + std::to_string((int)(Current.Cordinates.DistTo(Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos))) + XorStr("m)");

								if (Current.StaticInfo.IsFriend)
									Text += XorStr(" (friend)");

								bool Selected = (Current.StaticInfo.Ped == SelectedEntity.StaticInfo.Ped);

								if (ImGui::Selectable(Text.c_str(), &Selected))
								{
									SelectedEntity = Current;
								}
							}
							ImGui::PopID();
						}
					}
				}

				ImGui::EndListBox();
			}
		}
		ImGui::EndCustomChild();

		ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 + 10, 20));
		ImGui::CustomChild(XorStr("Selected Player Information"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 145));
		{
			if (SelectedEntity.StaticInfo.iIndex > 0)
			{
				ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), XorStr("Name: ")); ImGui::SameLine(); ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), SelectedEntity.StaticInfo.Name.c_str());
				ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), XorStr("Friend: ")); ImGui::SameLine(); ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), SelectedEntity.StaticInfo.IsFriend ? XorStr("True") : XorStr("False"));
				ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), XorStr("Net ID: ")); ImGui::SameLine(); ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), std::to_string(SelectedEntity.StaticInfo.NetId).c_str());
				ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), XorStr("Distance: ")); ImGui::SameLine(); ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), (std::to_string((int)(SelectedEntity.Cordinates.DistTo(Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos))) + XorStr("m")).c_str());

				Cheat::CWeaponManager* WeaponManager = SelectedEntity.StaticInfo.Ped->GetWeaponManager();
				if (WeaponManager)
				{
					Cheat::CWeaponInfo* WeaponInfo = WeaponManager->GetWeaponInfo();
					if (WeaponInfo)
					{
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.8f), XorStr("Weapon: ")); ImGui::SameLine(); ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), WeaponInfo->GetWeaponName().c_str());
					}
				}
			}
			else
			{
				ImGui::Text(XorStr("Select a player first!"));
			}
		}
		ImGui::EndCustomChild();

		ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 + 10, 20 + 145 + 20));
		ImGui::CustomChild(XorStr("Actions"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 120));
		{
			if (SelectedEntity.StaticInfo.iIndex > 0)
			{
				if (ImGui::Button(XorStr("Teleport to")))
				{
					Cheat::g_Fivem.TeleportObject((uintptr_t)Cheat::g_Fivem.GetLocalPlayerInfo().Ped,
						Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetNavigation(),
						Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetModelInfo(),
						SelectedEntity.Cordinates,
						SelectedEntity.Cordinates,
						true);
				}

				if (!SelectedEntity.StaticInfo.IsFriend)
				{
					if (ImGui::Button(XorStr("Add Friend")))
					{
						if (!Cheat::g_Fivem.AllEntitesList[SelectedEntity.StaticInfo.Ped].IsFriend || !SelectedEntity.StaticInfo.IsFriend)
							Cheat::g_Fivem.FriendList[SelectedEntity.StaticInfo.Ped] = SelectedEntity.StaticInfo;

						Cheat::g_Fivem.AllEntitesList[SelectedEntity.StaticInfo.Ped].IsFriend = true;
						SelectedEntity.StaticInfo.IsFriend = true;
					}
				}
				else
				{
					if (ImGui::Button(XorStr("Remove Friend")))
					{
						if (Cheat::g_Fivem.AllEntitesList[SelectedEntity.StaticInfo.Ped].IsFriend || SelectedEntity.StaticInfo.IsFriend)
							Cheat::g_Fivem.FriendList.erase(SelectedEntity.StaticInfo.Ped);

						Cheat::g_Fivem.AllEntitesList[SelectedEntity.StaticInfo.Ped].IsFriend = false;
						SelectedEntity.StaticInfo.IsFriend = false;
					}
				}
			}
			else
			{
				ImGui::Text(XorStr("Select a player first!"));
			}
		}
		ImGui::EndCustomChild();
	}

	void Interface::SettingsTab()
	{
		ImGui::SetCursorPos(ImVec2(20, 20));
		ImGui::CustomChild(XorStr("Config System"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 180));
		{
			if (ImGui::Button(XorStr("Load Config")))
			{
				Condif.SaveConfig();
			}

			if (ImGui::Button(XorStr("Save Config")))
			{
				Condif.LoadConfig();
			}

			if (ImGui::Button(XorStr("Export Config")))
			{
				Condif.ExportToClipboard();
			}

			if (ImGui::Button(XorStr("Import Config")))
			{
				Condif.ImportFromClipboard();
			}
		}
		ImGui::EndCustomChild();

		ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 + 10, 20));
		ImGui::CustomChild(XorStr("Extra"), ImVec2(ImGui::GetWindowSize().x / 2 - 30, 200));
		{
			ImGui::KeyBind(XorStr("Menu Bind"), &g_Options.General.MenuKey);

			ImGui::Checkbox(XorStr("Stream Mode"), &g_Options.General.CaptureBypass);

			ImGui::SliderInt(XorStr("Update Delay"), &g_Options.General.ThreadDelay, 0, 100, XorStr("%dms"));

			ImGui::ColorEdit4(XorStr("Friend Color"), g_Options.Misc.FriendColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);

			if (ImGui::Button(XorStr("Unload")))
			{
				g_Options.General.ShutDown = true;
			}
		}
		ImGui::EndCustomChild();
	}

	static bool particles = true;

	void Particles()
	{
		if (!particles)
			return;

		ImVec2 screen_size = { (float)GetSystemMetrics(SM_CXSCREEN), (float)GetSystemMetrics(SM_CYSCREEN) };

		static ImVec2 partile_pos[100];
		static ImVec2 partile_target_pos[100];
		static float partile_speed[100];
		static float partile_radius[100];

		for (int i = 1; i < 100; i++)
		{
			if (partile_pos[i].x == 0 || partile_pos[i].y == 0)
			{
				partile_pos[i].x = rand() % (int)screen_size.x + 1;
				partile_pos[i].y = 15.f;
				partile_speed[i] = 1 + rand() % 25;
				partile_radius[i] = rand() % 4;

				partile_target_pos[i].x = rand() % (int)screen_size.x;
				partile_target_pos[i].y = screen_size.y * 2;
			}

			partile_pos[i] = ImLerp(partile_pos[i], partile_target_pos[i], ImGui::GetIO().DeltaTime * (partile_speed[i] / 60));

			if (partile_pos[i].y > screen_size.y)
			{
				partile_pos[i].x = 0;
				partile_pos[i].y = 0;
			}

			ImGui::GetWindowDrawList()->AddCircleFilled(partile_pos[i], partile_radius[i], ImColor(174, 139, 148, 255 / 2));
		}
	}




	void Interface::RenderGui()
	{
		static bool showConsole = true;
		if (showConsole)
		{
			AllocConsole();
			HWND consoleWindow = GetConsoleWindow();

			// Setze den Konsolentitel
			SetConsoleTitleA("discord.gg/yuseicc");

			// Entferne die Schaltflächen zum Minimieren und Maximieren
			SetWindowLong(consoleWindow, GWL_STYLE, GetWindowLong(consoleWindow, GWL_STYLE) & ~WS_MAXIMIZEBOX & ~WS_MINIMIZEBOX & ~WS_SYSMENU);
			freopen("CONOUT$", "w", stdout);
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

			std::cout << R"(
        .--'''''''''--.
     .'      .---.      '.
    /    .-----------.    \
   /        .-----.        \
   |       .-.   .-.       |
   |      /   \ /   \      |
    \    | .-. | .-. |    /
     '-._| | | | | | |_.-'
         | '-' | '-' |
          \___/ \___/
       _.-'  /   \  `-._ 
     .' _.--|     |--._ '. 
     ' _...-|     |-..._ ' 
            |     |        
            '.___.'        
        )";
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
			std::cout << std::endl << "have fun using yusei.cc fivem!!" << std::endl;

			std::this_thread::sleep_for(std::chrono::seconds(3));
			FreeConsole();
			PostMessage(consoleWindow, WM_CLOSE, 0, 0);
			showConsole = false;
		}

		if (!bIsMenuOpen)
			return;

		ImGui::Begin("Main Menu", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
		ImGui::SetWindowSize(ImVec2(800, 450));

		Particles();

		if (ImGui::BeginTabBar("Tabs"))
		{
			if (ImGui::BeginTabItem("Aimbot"))
			{
				ImGui::BeginChild("AimbotChild", ImVec2(0, 0), true);
				AimbotTab();
				ImGui::EndChild();
				ImGui::EndTabItem();
			}
			if (ImGui::BeginTabItem("Visuals"))
			{
				ImGui::BeginChild("VisualsChild", ImVec2(0, 0), true);
				VisualsTab();
				ImGui::EndChild();
				ImGui::EndTabItem();
			}
			if (ImGui::BeginTabItem("Miscellaneous"))
			{
				ImGui::BeginChild("MiscellaneousChild", ImVec2(0, 0), true);
				MiscellaneousTab();
				ImGui::EndChild();
				ImGui::EndTabItem();
			}
			if (ImGui::BeginTabItem("Vehicles"))
			{
				ImGui::BeginChild("VehiclesChild", ImVec2(0, 0), true);
				VehiclesTab();
				ImGui::EndChild();
				ImGui::EndTabItem();
			}
			if (ImGui::BeginTabItem("Players"))
			{
				ImGui::BeginChild("PlayersChild", ImVec2(0, 0), true);
				PlayersTab();
				ImGui::EndChild();
				ImGui::EndTabItem();
			}
			if (ImGui::BeginTabItem("Settings"))
			{
				ImGui::BeginChild("SettingsChild", ImVec2(0, 0), true);
				SettingsTab();
				ImGui::EndChild();
				ImGui::EndTabItem();
			}

			ImGui::EndTabBar();
		}

		ImGui::End();
	}




	void Interface::WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		switch (uMsg)
		{
		case WM_SIZE:
			if (wParam != SIZE_MINIMIZED)
			{
				ResizeWidht = (UINT)LOWORD(lParam);
				ResizeHeight = (UINT)HIWORD(lParam);
			}
			break;
		}

		if (bIsMenuOpen)
		{
			ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);
		}
	}

	void Interface::HandleMenuKey()
	{
		static bool MenuKeyDown = false;
		if (GetAsyncKeyState(g_Options.General.MenuKey) & 0x8000)
		{
			if (!MenuKeyDown)
			{
				MenuKeyDown = true;
				bIsMenuOpen = !bIsMenuOpen;

				if (bIsMenuOpen)
				{
					SetWindowLong(hWindow, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE);
					SetForegroundWindow(hWindow);
				}
				else
				{
					SetWindowLong(hWindow, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_NOACTIVATE);
					SetForegroundWindow(hTargetWindow);
				}
			}
		}
		else
		{
			MenuKeyDown = false;
		}
	}

	void Interface::ShutDown()
	{
		ImGui_ImplDX11_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();
	}
}