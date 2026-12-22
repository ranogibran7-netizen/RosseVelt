-- RosseVelt | Delta Roblox UI
-- Palette: black + super dark blue (bukan AI slop neon)

local Players = game:GetService("Players")
local UIS = game:GetService("UserInputService")
local RS = game:GetService("RunService")
local CoreGui = game:GetService("CoreGui")

local LP = Players.LocalPlayer
local cam = workspace.CurrentCamera

local placeId = game.PlaceId
local gname = tostring(game.Name):lower()
local isRivalsOrArsenal = (placeId == 286090429) or (placeId == 17625359962)
    or gname:find("arsenal") ~= nil or gname:find("rivals") ~= nil

local DrawingLib = (typeof(Drawing) ~= "nil") and Drawing or nil

-- ================= STATE =================
local State = {
    aimbot = false,
    aimKey = Enum.KeyCode.Q,
    fov = 90,
    fovColor = Color3.fromRGB(220, 50, 50),
    espPlayer = false,
    espLine = false,
    destroyed = false,
}

-- ================= PALETTE =================
local C = {
    bg      = Color3.fromRGB(8, 12, 22),
    panel   = Color3.fromRGB(14, 20, 34),
    side    = Color3.fromRGB(10, 16, 28),
    accent  = Color3.fromRGB(30, 58, 138),
    accent2 = Color3.fromRGB(45, 78, 168),
    text    = Color3.fromRGB(205, 215, 235),
    muted   = Color3.fromRGB(95, 110, 135),
    stroke  = Color3.fromRGB(28, 40, 62),
    danger  = Color3.fromRGB(190, 50, 50),
    off     = Color3.fromRGB(24, 32, 48),
}

-- ================= HELPERS =================
local function corner(p, r)
    local c = Instance.new("UICorner")
    c.CornerRadius = UDim.new(0, r or 6)
    c.Parent = p
    return c
end

local function stroke(p, col, th)
    local s = Instance.new("UIStroke")
    s.Color = col or C.stroke
    s.Thickness = th or 1
    s.Parent = p
    return s
end

local function frame(parent, size, pos, col, name)
    local f = Instance.new("Frame")
    f.Size = size
    f.Position = pos
    f.BackgroundColor3 = col or C.panel
    f.BorderSizePixel = 0
    f.Name = name or "Frame"
    f.Parent = parent
    return f
end

local function label(parent, text, size, pos, col, bold)
    local l = Instance.new("TextLabel")
    l.Size = size
    l.Position = pos
    l.BackgroundTransparency = 1
    l.Text = text
    l.TextColor3 = col or C.text
    l.Font = bold and Enum.Font.GothamBold or Enum.Font.Gotham
    l.TextSize = 13
    l.TextXAlignment = Enum.TextXAlignment.Left
    l.Parent = parent
    return l
end

local function makeDrag(handle, target)
    local dragging, dragStart, startPos
    handle.InputBegan:Connect(function(input)
        if input.UserInputType == Enum.UserInputType.MouseButton1 or input.UserInputType == Enum.UserInputType.Touch then
            dragging = true
            dragStart = input.Position
            startPos = target.Position
            input.Changed:Connect(function()
                if input.UserInputState == Enum.UserInputState.End then
                    dragging = false
                end
            end)
        end
    end)
    handle.InputChanged:Connect(function(input)
        if dragging and (input.UserInputType == Enum.UserInputType.MouseMovement or input.UserInputType == Enum.UserInputType.Touch) then
            local d = input.Position - dragStart
            target.Position = UDim2.new(
                startPos.X.Scale, startPos.X.Offset + d.X,
                startPos.Y.Scale, startPos.Y.Offset + d.Y)
        end
    end)
end

-- ================= CLEANUP OLD =================
pcall(function()
    local old = CoreGui:FindFirstChild("RosseVelt")
    if old then old:Destroy() end
    local oldGui = game:GetService("Players").LocalPlayer:WaitForChild("PlayerGui", 2):FindFirstChild("RosseVelt")
    if oldGui then oldGui:Destroy() end
end)

-- ================= GUI ROOT =================
local gui = Instance.new("ScreenGui")
gui.Name = "RosseVelt"
gui.ResetOnSpawn = false
gui.ZIndexBehavior = Enum.ZIndexBehavior.Sibling
gui.DisplayOrder = 999
local parented = pcall(function() gui.Parent = gethui() end)
if not parented then
    pcall(function() gui.Parent = CoreGui end)
    if not gui.Parent then gui.Parent = LP:WaitForChild("PlayerGui") end
end

-- ================= MAIN FRAME =================
local main = frame(gui, UDim2.new(0, 460, 0, 320), UDim2.new(0.5, -230, 0.5, -160), C.bg, "Main")
corner(main, 10)
stroke(main, C.stroke, 1)
main.ClipsDescendants = true

local top = frame(main, UDim2.new(1, 0, 0, 32), UDim2.new(0, 0, 0, 0), C.panel, "Top")
corner(top, 10)

local topTitle = label(top, "RosseVelt  •  Valkyrie", UDim2.new(0, 240, 1, 0), UDim2.new(0, 12, 0, 0), C.muted, false)
topTitle.TextSize = 11

local minBtn = Instance.new("TextButton")
minBtn.Size = UDim2.new(0, 26, 0, 22)
minBtn.Position = UDim2.new(1, -60, 0, 5)
minBtn.BackgroundColor3 = C.panel
minBtn.Text = "–"
minBtn.TextColor3 = C.text
minBtn.Font = Enum.Font.GothamBold
minBtn.TextSize = 15
minBtn.AutoButtonColor = false
minBtn.Parent = top
corner(minBtn, 5)
stroke(minBtn, C.stroke, 1)

local closeBtn = Instance.new("TextButton")
closeBtn.Size = UDim2.new(0, 26, 0, 22)
closeBtn.Position = UDim2.new(1, -30, 0, 5)
closeBtn.BackgroundColor3 = C.danger
closeBtn.Text = "X"
closeBtn.TextColor3 = C.text
closeBtn.Font = Enum.Font.GothamBold
closeBtn.TextSize = 12
closeBtn.AutoButtonColor = false
closeBtn.Parent = top
corner(closeBtn, 5)

local side = frame(main, UDim2.new(0, 130, 1, -32), UDim2.new(0, 0, 0, 32), C.side, "Side")

local brand = label(side, "RosseVelt", UDim2.new(1, -16, 0, 28), UDim2.new(0, 12, 0, 10), C.text, true)
brand.TextSize = 17

frame(side, UDim2.new(1, -24, 0, 1), UDim2.new(0, 12, 0, 44), C.stroke)

local content = frame(main, UDim2.new(1, -130, 1, -32), UDim2.new(0, 130, 0, 32), C.panel, "Content")

-- ================= PAGES =================
local pages = {}
local navBtns = {}

local function makeNav(text, y, pageName)
    local b = Instance.new("TextButton")
    b.Size = UDim2.new(1, -16, 0, 36)
    b.Position = UDim2.new(0, 8, 0, y)
    b.BackgroundColor3 = C.side
    b.Text = "  " .. text
    b.TextColor3 = C.text
    b.Font = Enum.Font.Gotham
    b.TextSize = 13
    b.TextXAlignment = Enum.TextXAlignment.Left
    b.AutoButtonColor = false
    b.Parent = side
    corner(b, 6)
    navBtns[pageName] = b
    return b
end

local function switchPage(name)
    for k, p in pairs(pages) do
        p.Visible = (k == name)
    end
    for k, b in pairs(navBtns) do
        b.BackgroundColor3 = (k == name) and C.accent or C.side
    end
end

-- ===== DASHBOARD PAGE =====
local dashPage = frame(content, UDim2.new(1, -16, 1, -16), UDim2.new(0, 8, 0, 8), C.bg, "Dash")
corner(dashPage, 8)
stroke(dashPage, C.stroke, 1)
pages["Dashboard"] = dashPage

local kp = label(dashPage, "KEPEMILIKAN", UDim2.new(1, -24, 0, 20), UDim2.new(0, 14, 0, 16), C.muted, true)
kp.TextSize = 11

local owner = label(dashPage, "RosseVelt Dimiliki Oleh Valkyrie Dengan Nama RosseVelt", UDim2.new(1, -28, 0, 80), UDim2.new(0, 14, 0, 44), C.text, false)
owner.TextSize = 14
owner.TextWrapped = true
owner.TextYAlignment = Enum.TextYAlignment.Top

frame(dashPage, UDim2.new(1, -28, 0, 1), UDim2.new(0, 14, 0, 140), C.stroke)

local info = label(dashPage, "Map: " .. tostring(game.Name) .. "\nPlaceId: " .. tostring(placeId) .. "\nExecutor: Delta", UDim2.new(1, -28, 0, 80), UDim2.new(0, 14, 0, 156), C.muted, false)
info.TextSize = 12
info.TextWrapped = true
info.TextYAlignment = Enum.TextYAlignment.Top

-- ===== AIMBOT PAGE =====
local aimPage = frame(content, UDim2.new(1, -16, 1, -16), UDim2.new(0, 8, 0, 8), C.bg, "Aim")
corner(aimPage, 8)
stroke(aimPage, C.stroke, 1)
aimPage.Visible = false
pages["Aimbot"] = aimPage

local function makeToggle(parent, y, text, getState, setState)
    local row = frame(parent, UDim2.new(1, -24, 0, 40), UDim2.new(0, 12, 0, y), C.panel, "Row")
    corner(row, 8)
    stroke(row, C.stroke, 1)

    local lbl = label(row, text, UDim2.new(1, -70, 1, 0), UDim2.new(0, 12, 0, 0), C.text, false)
    lbl.TextSize = 13

    local sw = Instance.new("Frame")
    sw.Size = UDim2.new(0, 42, 0, 22)
    sw.Position = UDim2.new(1, -54, 0.5, -11)
    sw.BackgroundColor3 = getState() and C.accent or C.off
    sw.BorderSizePixel = 0
    sw.Parent = row
    corner(sw, 11)

    local knob = Instance.new("Frame")
    knob.Size = UDim2.new(0, 18, 0, 18)
    knob.Position = getState() and UDim2.new(1, -20, 0.5, -9) or UDim2.new(0, 2, 0.5, -9)
    knob.BackgroundColor3 = C.text
    knob.BorderSizePixel = 0
    knob.Parent = sw
    corner(knob, 9)

    local btn = Instance.new("TextButton")
    btn.Size = UDim2.new(1, 0, 1, 0)
    btn.BackgroundTransparency = 1
    btn.Text = ""
    btn.Parent = sw
    btn.MouseButton1Click:Connect(function()
        local nv = not getState()
        setState(nv)
        sw.BackgroundColor3 = nv and C.accent or C.off
        knob.Position = nv and UDim2.new(1, -20, 0.5, -9) or UDim2.new(0, 2, 0.5, -9)
    end)
    return row
end

makeToggle(aimPage, 12, "Aimbot (All Maps)", function() return State.aimbot end, function(v) State.aimbot = v end)

local kb = Instance.new("TextButton")
kb.Size = UDim2.new(1, -24, 0, 40)
kb.Position = UDim2.new(0, 12, 0, 60)
kb.BackgroundColor3 = C.panel
kb.Text = "Aimbot Keybind: " .. State.aimKey.Name
kb.TextColor3 = C.text
kb.Font = Enum.Font.Gotham
kb.TextSize = 13
kb.AutoButtonColor = false
kb.Parent = aimPage
corner(kb, 8)
stroke(kb, C.stroke, 1)

local waitingKey = false
kb.MouseButton1Click:Connect(function()
    waitingKey = true
    kb.Text = "Press any key..."
end)
UIS.InputBegan:Connect(function(input, gp)
    if gp then return end
    if input.UserInputType == Enum.UserInputType.Keyboard then
        if waitingKey then
            State.aimKey = input.KeyCode
            kb.Text = "Aimbot Keybind: " .. input.KeyCode.Name
            waitingKey = false
        elseif input.KeyCode == State.aimKey then
            State.aimbot = not State.aimbot
        end
    end
end)

local fovLbl = label(aimPage, "FOV: " .. State.fov, UDim2.new(1, -24, 0, 18), UDim2.new(0, 12, 0, 112), C.muted, false)
fovLbl.TextSize = 12

local track = Instance.new("Frame")
track.Size = UDim2.new(1, -24, 0, 8)
track.Position = UDim2.new(0, 12, 0, 138)
track.BackgroundColor3 = C.off
track.BorderSizePixel = 0
track.Parent = aimPage
corner(track, 4)

local fill = Instance.new("Frame")
fill.Size = UDim2.new(State.fov / 180, 0, 1, 0)
fill.BackgroundColor3 = C.accent
fill.BorderSizePixel = 0
fill.Parent = track
corner(fill, 4)

local knobF = Instance.new("Frame")
knobF.Size = UDim2.new(0, 14, 0, 14)
knobF.Position = UDim2.new(State.fov / 180, -7, 0.5, -7)
knobF.BackgroundColor3 = C.text
knobF.BorderSizePixel = 0
knobF.Parent = track
corner(knobF, 7)

local draggingF = false
track.InputBegan:Connect(function(inp)
    if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
        draggingF = true
    end
end)
UIS.InputEnded:Connect(function(inp)
    if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
        draggingF = false
    end
end)
UIS.InputChanged:Connect(function(inp)
    if draggingF and (inp.UserInputType == Enum.UserInputType.MouseMovement or inp.UserInputType == Enum.UserInputType.Touch) then
        local absx = track.AbsolutePosition.X
        local w = track.AbsoluteSize.X
        local rel = math.clamp((inp.Position.X - absx) / w, 0, 1)
        State.fov = math.floor(rel * 180)
        fill.Size = UDim2.new(rel, 0, 1, 0)
        knobF.Position = UDim2.new(rel, -7, 0.5, -7)
        fovLbl.Text = "FOV: " .. State.fov
    end
end)

label(aimPage, "FOV Color", UDim2.new(1, -24, 0, 18), UDim2.new(0, 12, 0, 168), C.muted, false).TextSize = 12

local swatches = {
    {Color3.fromRGB(220, 50, 50)},
    {Color3.fromRGB(220, 200, 60)},
    {Color3.fromRGB(70, 190, 90)},
    {Color3.fromRGB(40, 80, 180)},
    {Color3.fromRGB(20, 20, 25)},
    {Color3.fromRGB(140, 70, 200)},
}
for i, c in ipairs(swatches) do
    local sw = Instance.new("TextButton")
    sw.Size = UDim2.new(0, 30, 0, 22)
    sw.Position = UDim2.new(0, 12 + (i - 1) * 36, 0, 192)
    sw.BackgroundColor3 = c[1]
    sw.Text = ""
    sw.AutoButtonColor = false
    sw.Parent = aimPage
    corner(sw, 4)
    stroke(sw, C.stroke, 1)
    sw.MouseButton1Click:Connect(function()
        State.fovColor = c[1]
    end)
end

-- ===== ESP PAGE =====
local espPage = frame(content, UDim2.new(1, -16, 1, -16), UDim2.new(0, 8, 0, 8), C.bg, "Esp")
corner(espPage, 8)
stroke(espPage, C.stroke, 1)
espPage.Visible = false
pages["ESP"] = espPage

makeToggle(espPage, 12, "ESP Player (Rivals & Arsenal)", function() return State.espPlayer end, function(v)
    State.espPlayer = v
    if not v then
        for _, plr in ipairs(Players:GetPlayers()) do
            local ch = plr.Character
            if ch and ch:FindFirstChild("Head") then
                local bb = ch.Head:FindFirstChild("RosseVeltName")
                if bb then bb:Destroy() end
            end
        end
    end
end)

label(espPage, "Hanya aktif di map Rivals & Arsenal", UDim2.new(1, -24, 0, 16), UDim2.new(0, 12, 0, 54), C.muted, false).TextSize = 11

makeToggle(espPage, 80, "ESP Line (All Maps)", function() return State.espLine end, function(v) State.espLine = v end)

-- ================= NAV =================
local navDash = makeNav("Dashboard", 56, "Dashboard")
local navAim = makeNav("Aimbot", 96, "Aimbot")
local navEsp = makeNav("ESP", 136, "ESP")

navDash.MouseButton1Click:Connect(function() switchPage("Dashboard") end)
navAim.MouseButton1Click:Connect(function() switchPage("Aimbot") end)
navEsp.MouseButton1Click:Connect(function() switchPage("ESP") end)

switchPage("Dashboard")

makeDrag(top, main)

-- Reopen tab
local reopen = Instance.new("TextButton")
reopen.Size = UDim2.new(0, 44, 0, 44)
reopen.Position = UDim2.new(0, 20, 0, 20)
reopen.BackgroundColor3 = C.panel
reopen.Text = "R"
reopen.TextColor3 = C.text
reopen.Font = Enum.Font.GothamBold
reopen.TextSize = 16
reopen.AutoButtonColor = false
reopen.Visible = false
reopen.Parent = gui
corner(reopen, 22)
stroke(reopen, C.accent, 2)
makeDrag(reopen, reopen)
reopen.MouseButton1Click:Connect(function()
    reopen.Visible = false
    main.Visible = true
end)

minBtn.MouseButton1Click:Connect(function()
    main.Visible = false
    reopen.Visible = true
end)

-- Floating button A
local floatBtn = Instance.new("TextButton")
floatBtn.Size = UDim2.new(0, 56, 0, 56)
floatBtn.Position = UDim2.new(0, 20, 0, 220)
floatBtn.BackgroundColor3 = C.accent
floatBtn.Text = "A"
floatBtn.TextColor3 = C.text
floatBtn.Font = Enum.Font.GothamBold
floatBtn.TextSize = 22
floatBtn.AutoButtonColor = false
floatBtn.Parent = gui
corner(floatBtn, 28)
stroke(floatBtn, C.accent2, 2)

local fDrag, fStart, fPos, fMoved
floatBtn.InputBegan:Connect(function(inp)
    if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
        fDrag = true
        fMoved = false
        fStart = inp.Position
        fPos = floatBtn.Position
    end
end)
UIS.InputChanged:Connect(function(inp)
    if fDrag and (inp.UserInputType == Enum.UserInputType.MouseMovement or inp.UserInputType == Enum.UserInputType.Touch) then
        local d = inp.Position - fStart
        if d.Magnitude > 4 then fMoved = true end
        floatBtn.Position = UDim2.new(fPos.X.Scale, fPos.X.Offset + d.X, fPos.Y.Scale, fPos.Y.Offset + d.Y)
    end
end)
UIS.InputEnded:Connect(function(inp)
    if fDrag and (inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch) then
        fDrag = false
        if not fMoved then State.aimbot = not State.aimbot end
    end
end)

-- ================= AIMBOT TARGET =================
local function getTarget()
    local center = cam.ViewportSize / 2
    local best, bestDist = nil, State.fov
    for _, plr in ipairs(Players:GetPlayers()) do
        if plr ~= LP and plr.Character then
            local head = plr.Character:FindFirstChild("Head")
            local hum = plr.Character:FindFirstChildOfClass("Humanoid")
            if head and hum and hum.Health > 0 then
                local pos, on = cam:WorldToViewportPoint(head.Position)
                if on then
                    local d = (Vector2.new(pos.X, pos.Y) - center).Magnitude
                    if d < bestDist then
                        bestDist = d
                        best = head
                    end
                end
            end
        end
    end
    return best
end

-- ================= ESP PLAYER =================
local function applyBillboard(plr)
    local ch = plr.Character
    if not ch then return end
    local head = ch:FindFirstChild("Head")
    if not head then return end
    if head:FindFirstChild("RosseVeltName") then return end

    local bb = Instance.new("BillboardGui")
    bb.Name = "RosseVeltName"
    bb.Size = UDim2.new(0, 200, 0, 30)
    bb.StudsOffset = Vector3.new(0, 2.5, 0)
    bb.AlwaysOnTop = true
    bb.Parent = head

    local tl = Instance.new("TextLabel")
    tl.Size = UDim2.new(1, 0, 1, 0)
    tl.BackgroundTransparency = 1
    tl.Text = plr.Name
    tl.TextColor3 = C.text
    tl.TextStrokeTransparency = 0.3
    tl.TextStrokeColor3 = C.bg
    tl.Font = Enum.Font.GothamBold
    tl.TextSize = 14
    tl.Parent = bb
end

-- ================= DRAWING: FOV + LINE =================
local fovCircle
if DrawingLib then
    fovCircle = DrawingLib.new("Circle")
    fovCircle.Thickness = 1.5
    fovCircle.Filled = false
    fovCircle.NumSides = 60
    fovCircle.Color = State.fovColor
    fovCircle.Visible = false
end

local linePool = {}
local function updateLines()
    if not DrawingLib then return end
    for _, l in pairs(linePool) do l.Visible = false end
    if not State.espLine then return end
    local vp = cam.ViewportSize
    for _, plr in ipairs(Players:GetPlayers()) do
        if plr ~= LP and plr.Character then
            local head = plr.Character:FindFirstChild("Head")
            if head then
                local sp, on = cam:WorldToViewportPoint(head.Position)
                local l = linePool[plr]
                if not l then
                    l = DrawingLib.new("Line")
                    l.Thickness = 1.5
                    l.Transparency = 0.15
                    linePool[plr] = l
                end
                if on then
                    l.From = Vector2.new(vp.X / 2, vp.Y)
                    l.To = Vector2.new(sp.X, sp.Y)
                    l.Color = State.fovColor
                    l.Visible = true
                end
            end
        end
    end
end

-- ================= MAIN LOOP =================
local conn = RS.RenderStepped:Connect(function()
    if State.destroyed then return end
    cam = workspace.CurrentCamera
    if not cam then return end

    floatBtn.BackgroundColor3 = State.aimbot and C.accent2 or C.accent

    if fovCircle then
        if State.aimbot then
            fovCircle.Visible = true
            fovCircle.Position = Vector2.new(cam.ViewportSize.X / 2, cam.ViewportSize.Y / 2)
            fovCircle.Radius = State.fov
            fovCircle.Color = State.fovColor
        else
            fovCircle.Visible = false
        end
    end

    if State.aimbot then
        local t = getTarget()
        if t then
            local goal = CFrame.lookAt(cam.CFrame.Position, t.Position)
            cam.CFrame = cam.CFrame:Lerp(goal, 0.35)
        end
    end

    updateLines()

    if State.espPlayer and isRivalsOrArsenal then
        for _, plr in ipairs(Players:GetPlayers()) do
            if plr ~= LP then applyBillboard(plr) end
        end
    end
end)

-- ================= CLEANUP (X) =================
local function cleanup()
    State.destroyed = true
    if conn then pcall(function() conn:Disconnect() end) end
    if fovCircle then pcall(function() fovCircle:Remove() end) end
    for _, l in pairs(linePool) do pcall(function() l:Remove() end) end
    pcall(function() gui:Destroy() end)
end

closeBtn.MouseButton1Click:Connect(cleanup)

LP.AncestryChanged:Connect(function(_, parent)
    if not parent then clea
