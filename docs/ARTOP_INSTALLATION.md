# Artop Installation Guide

## What is Artop?
Artop (Authoring Tool Platform) is an Eclipse-based IDE for AUTOSAR development, providing tools for:
- AUTOSAR XML editing (ARXML files)
- Software component design
- System configuration
- ECU configuration

## Installation Steps

### Option 1: Download from Eclipse Artop Project

1. **Download Artop:**
   - Visit: https://www.eclipse.org/artop/downloads.php
   - Or direct download: https://archive.eclipse.org/artop/drops/
   - Recommended version: Artop 4.x or later

2. **Extract the archive:**
   - Extract to: `C:\Program Files\Artop\` 
   - Or any location of your choice

3. **Install Java JDK 11 (Already Installed ✓):**
   - You already have: `C:\Program Files\Eclipse Adoptium\jdk-11.0.29.7-hotspot`

4. **Configure Artop to use correct Java:**
   - Navigate to your Artop installation folder
   - Edit `Artop.ini` (or `eclipse.ini`)
   - Add these lines at the TOP of the file (before -vmargs):
     ```
     -vm
     C:\Program Files\Eclipse Adoptium\jdk-11.0.29.7-hotspot\bin\javaw.exe
     ```

5. **Launch Artop:**
   - After installation, update `Launch_Artop.bat` with the correct path
   - Or run Artop.exe directly

### Option 2: Use Eclipse with AUTOSAR Plugin

If Artop is not available:

1. **Download Eclipse IDE:**
   - Eclipse Modeling Tools: https://www.eclipse.org/downloads/packages/
   - Choose: Eclipse Modeling Tools (includes EMF)

2. **Install AUTOSAR plugins:**
   - Help → Install New Software
   - Add Artop update site: https://download.eclipse.org/artop/updates/
   - Select AUTOSAR packages to install

### Option 3: Alternative AUTOSAR Tools

If Artop is unavailable, consider these alternatives for AUTOSAR development:

1. **Vector DaVinci Developer/Configurator** (Commercial - you have experience)
2. **AUTOSAR Builder** (Eclipse plugin)
3. **EB tresos Studio** (Elektrobit)
4. **Arctic Core Studio**

## After Installation

Update the Artop path in `Launch_Artop.bat`:

1. Open: `c:\Workspace Embedded\Launch_Artop.bat`
2. Find the section checking Artop paths
3. Add your installation path, for example:
   ```batch
   if exist "C:\YourPath\Artop\Artop.exe" set "ARTOP_PATH=C:\YourPath\Artop\Artop.exe"
   ```

## Verification

After installation, verify by running:
```cmd
"c:\Workspace Embedded\Launch_Artop.bat"
```

The script will automatically use the correct Java JDK 11 installation.

## Current System Status

✓ Java JDK 11 installed: `C:\Program Files\Eclipse Adoptium\jdk-11.0.29.7-hotspot`
✓ Launch script created: `c:\Workspace Embedded\Launch_Artop.bat`
✗ Artop not found - needs to be installed

## For Lucid Motors Interview

You can mention:
- Experience with Vector DaVinci tools (from your resume)
- Familiarity with AUTOSAR toolchain and development environment
- Ability to work with ARXML files and ECU configuration
- Knowledge of alternative AUTOSAR development tools
