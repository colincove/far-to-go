$startDirectory = (Get-Location).Path
$flatcSearchDirectory = Join-Path $startDirectory 'flatbuffer'
$flatcFile = $null

if (Test-Path -LiteralPath $flatcSearchDirectory -PathType Container) {
	$flatcFile = Get-ChildItem -LiteralPath $flatcSearchDirectory -Filter 'flatc.exe' -File -Recurse -ErrorAction SilentlyContinue |
		Select-Object -First 1
}

if ($null -eq $flatcFile) {
	$flatcFile = Get-ChildItem -LiteralPath $startDirectory -Filter 'flatc.exe' -File -Recurse -ErrorAction SilentlyContinue |
		Select-Object -First 1
}

if ($null -eq $flatcFile) {
	Write-Host "Generation failed: unable to find flatc.exe in '$flatcSearchDirectory' or elsewhere below '$startDirectory'."
	exit 1
}

$flatcPath = $flatcFile.FullName
Write-Host "Found flatc.exe at: $flatcPath"

$generatedFileCount = 0
$generationFailed = $false

function Get-FbsDirectories {
	param(
		[string]$RootDirectory,
		[bool]$IsRoot
	)

	foreach ($directory in Get-ChildItem -LiteralPath $RootDirectory -Directory) {
		if ($IsRoot -and ($directory.Name -ieq 'flatbuffers' -or $directory.Name -ieq 'build')) {
			continue
		}

		if ($directory.Name -ieq 'fbs') {
			$directory
			continue
		}

		Get-FbsDirectories -RootDirectory $directory.FullName -IsRoot $false
	}
}

$directories = @(Get-FbsDirectories -RootDirectory $startDirectory -IsRoot $true)

foreach ($directory in $directories) {
	$templates = @(Get-ChildItem -LiteralPath $directory.FullName -Filter '*.fbs' -File)

	if ($templates.Count -eq 0) {
		continue
	}

	$outputDirectory = Join-Path $directory.FullName 'fbs_generated'
	New-Item -ItemType Directory -Path $outputDirectory -Force | Out-Null

	Push-Location -LiteralPath $directory.FullName
	try {
		& $flatcPath --cpp -o $outputDirectory @($templates.Name)
		if ($LASTEXITCODE -ne 0) {
			throw "flatc failed while processing '$($directory.FullName)' with exit code $LASTEXITCODE."
		}

		$generatedFileCount += @(Get-ChildItem -LiteralPath $outputDirectory -File).Count
	}
	catch {
		Write-Error $_.Exception.Message
		$generationFailed = $true
	}
	finally {
		Pop-Location
	}
}

if ($generationFailed) {
	Write-Host 'Generation failed.'
	exit 1
}

Write-Host "Generation succeeded. Found $generatedFileCount generated file(s)."
