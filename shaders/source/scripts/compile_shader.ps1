$shaderName = $args[0]
$sourceDirectory = $args[1]

if ($sourceDirectory -eq $null)
{
    $sourceDirectory = ".\..\hlsl"
    "Source directory parameter in arg position index 1 not found. Setting to default $sourceDirectory"
}

$outDirectory =  ".\..\..\bin"
$resolvedOutDirectory = Resolve-Path $outDirectory

"Starting Shader compile for '$shaderName'"

if (Test-Path -Path $outDirectory)
{
    "Output Path Found at '$resolvedOutDirectory'"
} 
else 
{
    "Path not found. Creating new at '$resolvedOutDirectory'"
    mkdir $outDirectory
}

$csoPath = "$outDirectory\v_$shaderName.cso"
$asmPath = "$outDirectory\v_$shaderName.asm"

#These options will generate pdb output. These are symbols loaded by PIX to debug the shaders.
#-Zi -Fd

#replaced -Od with -O0 to disable optimizations. This allows me to view all variables when debugging. 
dxc "$sourceDirectory\$($shaderName)_vs.hlsl" -T vs_6_0 -E VS -Fo $csoPath -Fc $asmPath -O0 -Zi -Fd "$outDirectory\"

"$csoPath"
"$asmPath"

$csoPath = "$outDirectory\p_$shaderName.cso"
$asmPath = "$outDirectory\p_$shaderName.asm"

dxc "$sourceDirectory\$($shaderName)_ps.hlsl" -T ps_6_0 -E PS -Fo $csoPath -Fc $asmPath -Od -Zi -Fd "$outDirectory\"

"$csoPath"
"$asmPath"