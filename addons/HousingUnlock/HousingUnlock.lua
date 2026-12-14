local function UnlockHousing()
    -- The client gates the housing dashboard on this call and never sees a server packet
    -- that would flip it on a private realm, so make it answer "available" unconditionally.
    if C_Housing and C_Housing.IsHousingServiceEnabled then
        C_Housing.IsHousingServiceEnabled = function() return true end
    end

    -- The micro menu button disables itself right after checking that same call.
    if HousingMicroButtonMixin and HousingMicroButtonMixin.UpdateMicroButton then
        hooksecurefunc(HousingMicroButtonMixin, "UpdateMicroButton", function(button)
            button:Enable()
            button.disabledTooltip = nil
        end)
    end
end

local frame = CreateFrame("Frame")
frame:RegisterEvent("PLAYER_LOGIN")
frame:SetScript("OnEvent", UnlockHousing)

-- Also expose a slash command so the addon can be tested without the key bind.
SLASH_HOUSINGUNLOCK1 = "/hunlock"
SlashCmdList["HOUSINGUNLOCK"] = function()
    UnlockHousing()

    if not HousingDashboardFrame then
        C_AddOns.LoadAddOn("Blizzard_HousingDashboard")
    end

    if HousingDashboardFrame then
        ToggleFrame(HousingDashboardFrame)
        print("|cff33ff99Housing Unlock|r: dashboard opened")
    else
        print("|cff33ff99Housing Unlock|r: Blizzard_HousingDashboard did not load")
    end
end
