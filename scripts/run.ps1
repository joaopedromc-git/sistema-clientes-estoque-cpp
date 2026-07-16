$ErrorActionPreference = "Stop"

$ProjectRoot = Split-Path -Parent $PSScriptRoot
$BuildDirectory = Join-Path $ProjectRoot "build"
$ConfigFile = Join-Path $PSScriptRoot "config.local.ps1"

$MsysDirectory = "C:\msys64\ucrt64\bin"
$CmakeExecutable = Join-Path $MsysDirectory "cmake.exe"
$CompilerExecutable = Join-Path $MsysDirectory "g++.exe"
$NinjaExecutable = Join-Path $MsysDirectory "ninja.exe"

if (-not (Test-Path $CmakeExecutable)) {
    throw "CMake nao encontrado em: $CmakeExecutable"
}

if (-not (Test-Path $CompilerExecutable)) {
    throw "G++ nao encontrado em: $CompilerExecutable"
}

if (-not (Test-Path $NinjaExecutable)) {
    throw "Ninja nao encontrado em: $NinjaExecutable"
}

# Necessário para o executável localizar libpqxx, libpq e outras DLLs.
$env:Path = "$MsysDirectory;$env:Path"

if (-not (Test-Path $ConfigFile)) {
    throw "Arquivo de configuracao nao encontrado: $ConfigFile"
}

. $ConfigFile

if ([string]::IsNullOrWhiteSpace($env:DATABASE_URL)) {
    throw "DATABASE_URL nao configurada em scripts/config.local.ps1."
}

Push-Location $ProjectRoot

try {
    Write-Host "Configurando o projeto..."

    & $CmakeExecutable `
        -S $ProjectRoot `
        -B $BuildDirectory `
        -G Ninja `
        -DCMAKE_BUILD_TYPE=Debug `
        "-DCMAKE_CXX_COMPILER=$CompilerExecutable" `
        "-DCMAKE_MAKE_PROGRAM=$NinjaExecutable" `
        "-DCMAKE_PREFIX_PATH=C:/msys64/ucrt64"

    if ($LASTEXITCODE -ne 0) {
        throw "Erro durante a configuracao do CMake."
    }

    Write-Host "Compilando o projeto..."

    & $CmakeExecutable --build $BuildDirectory

    if ($LASTEXITCODE -ne 0) {
        throw "Erro durante a compilacao."
    }

    $Executable = Join-Path $BuildDirectory "sistema_vendas.exe"

    if (-not (Test-Path $Executable)) {
        throw "Executavel nao encontrado em: $Executable"
    }

    Write-Host ""
    Write-Host "Iniciando o sistema..."
    Write-Host ""

    & $Executable

    if ($LASTEXITCODE -ne 0) {
        throw "O sistema foi encerrado com o codigo $LASTEXITCODE."
    }
}
finally {
    Pop-Location
}