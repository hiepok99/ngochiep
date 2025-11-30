local P,T=game:GetService("Players"),game:GetService("TweenService")
local p=P.LocalPlayer

-- GUI
local g=Instance.new("ScreenGui",p:WaitForChild("PlayerGui"))
g.IgnoreGuiInset=true; g.ResetOnSpawn=false

local bg=Instance.new("Frame",g)
bg.Size=UDim2.new(1,0,1,0)
bg.BackgroundColor3=Color3.new(0,0,0)
bg.BackgroundTransparency=0.3

-- Avatar Viewport
local vp=Instance.new("ViewportFrame",g)
vp.AnchorPoint=Vector2.new(0.5,0.5)
vp.Position=UDim2.new(0.5,-150,0.5,0)
vp.Size=UDim2.new(0,100,0,100)
vp.BackgroundTransparency=1

-- Tạo nhân vật trong viewport
local charClone=p.Character:Clone()
for _,v in pairs(charClone:GetDescendants()) do
 if v:IsA("Script") or v:IsA("LocalScript") then
  v:Destroy()
 end
end
charClone.Parent=vp

local cam=Instance.new("Camera",vp)
vp.CurrentCamera=cam
cam.CFrame=CFrame.new(Vector3.new(0,2,5), Vector3.new(0,2,0))

-- Logo
local logo=Instance.new("ImageLabel",g)
logo.AnchorPoint=Vector2.new(0.5,0.5)
logo.Position=UDim2.new(0.5,100,0.5,0)
logo.Size=UDim2.new(0,0,0,0)
logo.BackgroundTransparency=1
logo.Image="rbxassetid://102507186306602"
logo.ImageTransparency=1

-- Zoom logo
T:Create(logo,TweenInfo.new(1,Enum.EasingStyle.Elastic,Enum.EasingDirection.Out),
 {Size=UDim2.new(0,150,0,150),ImageTransparency=0}):Play()

-- Glitch đơn giản
local function glitch()
 for i=1,6 do
  logo.Rotation=logo.Rotation+math.random(-8,8)
  logo.Position=UDim2.new(0.5,100+math.random(-4,4),0.5,math.random(-4,4))
  task.wait(0.03)
 end
 logo.Rotation=0
 logo.Position=UDim2.new(0.5,100,0.5,0)
end
task.delay(0.4,glitch)
task.delay(0.9,glitch)

-- Text
local msg=Instance.new("TextLabel",g)
msg.AnchorPoint=Vector2.new(0.5,0)
msg.Position=UDim2.new(0.5,0,0.75,0)
msg.Size=UDim2.new(0,300,0,40)
msg.BackgroundTransparency=1
msg.Text="KIÊN ĐẸP TRAI"
msg.TextColor3=Color3.fromRGB(0,255,255)
msg.Font=Enum.Font.GothamBlack
msg.TextScaled=true
msg.TextStrokeTransparency=0
msg.TextStrokeColor3=Color3.new(0,0,0)
msg.TextTransparency=1

T:Create(msg,TweenInfo.new(0.8),{TextTransparency=0}):Play()

-- Fade out
task.wait(2)
for _,obj in pairs({logo,msg,bg,vp}) do
 T:Create(obj,TweenInfo.new(0.8),{[obj:IsA("TextLabel") and "TextTransparency" or "ImageTransparency"]=1}):Play()
end

task.wait(1)
g:Destroy()

-- Loadstring (sau intro)
local url="YOUR_URL_HERE"
pcall(function()
 loadstring(game:HttpGet(url))()
end)
