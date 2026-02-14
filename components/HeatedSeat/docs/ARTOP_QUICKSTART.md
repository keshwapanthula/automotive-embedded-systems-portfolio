# Artop Quick Start - 3 Simple Steps

**Don't worry! Just follow these 3 steps:**

---

## ⚡ STEP 1: Run Import Script (10 seconds)

1. Open Windows Explorer
2. Go to: `C:\Workspace Embedded\components\HeatedSeat\`
3. **Double-click**: `Import_To_Artop.bat`
4. Wait for "Import Complete!" message
5. Press any key to close

**What it does:** Copies all your ARXML files to Artop workspace automatically.

---

## ⚡ STEP 2: Open Artop (20 seconds)

1. Open Windows Explorer
2. Go to: `D:\ARTOP\`
3. **Double-click**: `Launch_Artop.bat`
4. Wait for Artop to start (takes ~30 seconds)

**What you'll see:**
```
Artop Eclipse window opens
Title bar says: "Artop - workspace"
```

---

## ⚡ STEP 3: Open Your Project (30 seconds)

### Method A: If Project Explorer is Empty

1. In Artop menu: **File → Open Projects from File System...**
2. Click **Directory...** button
3. Navigate to: `D:\ARTOP\artop-demo-4.16.0-win32_64\workspace\HeatedSeat`
4. Click **Select Folder**
5. Click **Finish**

### Method B: If You See "HeatedSeat" Project

1. In **Project Explorer** (left panel)
2. Click the small arrow next to `HeatedSeat` to expand it
3. You should see:
   ```
   HeatedSeat
   ├── arxml/
   │   ├── heatedseat.arxml
   │   ├── SystemDescription.arxml
   │   ├── EcuConfiguration.arxml
   │   ├── ComStackConfiguration.arxml
   │   └── MemoryConfiguration.arxml
   └── docs/
   ```

---

## 🎯 Now Open Your First ARXML File

1. In **Project Explorer**, expand `HeatedSeat → arxml`
2. **Double-click** on `heatedseat.arxml`
3. File opens in main editor area

**What you'll see:**

```
┌─────────────────────────────────────────────┐
│ heatedseat.arxml                         X  │  ← Tab at top
├─────────────────────────────────────────────┤
│                                             │
│  AR-PACKAGES                                │
│  └─ ARRoot                                  │
│      ├─ HeatingControllerType               │
│      │   ├─ PORTS                           │
│      │   │   ├─ P_SeatSwitchLeft            │
│      │   │   ├─ P_SeatSwitchRight           │
│      │   │   └─ ...                         │
│      │   └─ INTERNAL-BEHAVIORS              │
│      │       └─ RUNNABLES (6)               │
│      ├─ CoilType                            │
│      ├─ LedDialType                         │
│      └─ Interfaces (3)                      │
│                                             │
└─────────────────────────────────────────────┘
```

---

## ✅ Success! You're Done!

You can now:
- Click on any element in the tree to view its properties
- Expand **RUNNABLES** to see your 6 runnables
- View **PORTS** to see the 6 ports
- Open other ARXML files (SystemDescription.arxml, etc.)

---

## 🆘 Troubleshooting

### Problem: "Project Explorer is empty after Step 3"

**Fix:**
1. Click **File → Refresh** or press `F5`
2. If still empty, restart Artop

### Problem: "Import script shows error"

**Fix:**
1. Check paths in error message
2. Make sure Artop is installed at: `D:\ARTOP\artop-demo-4.16.0-win32_64\`
3. Run script again

### Problem: "Cannot open .arxml file - error shown"

**Fix:**
1. Close the file
2. In Project Explorer, right-click on file
3. Select **Open With → Text Editor**
4. If you see XML text, file is valid
5. Try opening again with **XML Editor**

### Problem: "Artop won't start"

**Fix:**
1. Make sure Java is installed
2. Check: `C:\Program Files\Eclipse Adoptium\jdk-11.0.29.7-hotspot\`
3. Run `Launch_Artop.bat` from command prompt to see error

---

## 📸 What Each Step Should Look Like

### After Step 1 (Import Script):
```
C:\Workspace Embedded\components\HeatedSeat> Import_To_Artop.bat

============================================
 Artop HeatedSeat Component Import Script
============================================

Step 1: Creating Artop project folder...
  - Created project folder: HeatedSeat

Step 2: Creating arxml subfolder...
  - Created arxml folder

Step 3: Copying ARXML files...
  - Copied all ARXML files

... Import Complete!
```

### After Step 2 (Launch Artop):
```
Artop splash screen appears
↓
Loading...
↓
Main window opens with:
- Menu bar (File, Edit, View...)
- Toolbar with icons
- Project Explorer (left panel)
- Main editor area (center)
- Properties view (bottom)
```

### After Step 3 (Open Project):
```
Project Explorer shows:

📁 HeatedSeat
  📁 arxml
    📄 heatedseat.arxml
    📄 SystemDescription.arxml
    📄 EcuConfiguration.arxml
    📄 ComStackConfiguration.arxml
    📄 MemoryConfiguration.arxml
  📁 docs
    📄 ARTOP_IMPORT_GUIDE.md
    📄 LAYER_ARCHITECTURE.md
```

---

## 🎓 What to Do in Interview

1. **Run the import script**
   - Shows automation skills

2. **Open Artop and show the project**
   - "This is my AUTOSAR component in Artop"

3. **Open heatedseat.arxml**
   - Expand the tree
   - Show ports, runnables, interfaces

4. **Explain**:
   - "I created these ARXML files following AUTOSAR 4.0 specification"
   - "Artop validates the structure is correct"
   - "In production, tools like DaVinci would generate code from this"
   - "I manually coded the integration to demonstrate understanding"

---

## 💡 That's It!

You don't need to learn all of Artop's features. Just:
1. ✅ Run the import script
2. ✅ Open Artop
3. ✅ Show your ARXML files
4. ✅ Explain what they represent

**The detailed guide (ARTOP_IMPORT_GUIDE.md) is there if you want to explore more later.**

**For now, just follow these 3 steps and you're ready for the interview!**
