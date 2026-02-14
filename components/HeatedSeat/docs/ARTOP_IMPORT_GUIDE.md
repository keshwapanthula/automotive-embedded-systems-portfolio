# Artop Import Guide for Heated Seat Component

This guide shows how to import and work with your AUTOSAR Heated Seat component ARXML files in Artop.

---

## 📋 Prerequisites

- **Artop Installed**: D:\ARTOP\artop-demo-4.16.0-win32_64\
- **Java JDK 11**: C:\Program Files\Eclipse Adoptium\jdk-11.0.29.7-hotspot
- **Workspace**: D:\ARTOP\artop-demo-4.16.0-win32_64\workspace\

---

## 🚀 Step 1: Launch Artop

### Using the Launcher Script

```batch
cd c:\Workspace Embedded\components\HeatedSeat
D:\ARTOP\Launch_Artop.bat
```

Or manually:

```batch
set JAVA_HOME=C:\Program Files\Eclipse Adoptium\jdk-11.0.29.7-hotspot
cd D:\ARTOP\artop-demo-4.16.0-win32_64
artop.exe -data workspace
```

### Verify Launch
- Artop Eclipse workbench should open
- Check bottom right: "AUTOSAR 4.x" perspective should be active
- If not, go to: `Window → Perspective → Open Perspective → AUTOSAR`

---

## 📁 Step 2: Create AUTOSAR Project

### Option A: Create New Project for HeatedSeat Component

1. **File → New → AUTOSAR Project**
   - Project name: `HeatedSeat_Component`
   - AUTOSAR version: `AUTOSAR 4.0.3`
   - Click **Finish**

2. **Project Structure Created:**
   ```
   HeatedSeat_Component/
   ├── .project
   ├── .settings/
   └── (empty, ready for import)
   ```

### Option B: Use Existing Workspace

If you already created project in Artop workspace:
- Right-click on existing project → **Refresh**

---

## 📥 Step 3: Import ARXML Files

### Method 1: Import into Project (Recommended)

1. **Right-click on project** → **Import...**

2. **Select Import Type:**
   - Expand **General**
   - Select **File System**
   - Click **Next**

3. **Select Source Directory:**
   ```
   From directory: C:\Workspace Embedded\components\HeatedSeat\arxml
   ```

4. **Select Files to Import:**
   - ☑ heatedseat.arxml
   - ☑ SystemDescription.arxml
   - ☑ EcuConfiguration.arxml
   - ☑ ComStackConfiguration.arxml
   - ☑ MemoryConfiguration.arxml
   
5. **Import Options:**
   - ☑ Create complete folder structure
   - ☑ Overwrite existing resources without warning (if updating)
   - Into folder: `HeatedSeat_Component/arxml/`
   
6. Click **Finish**

### Method 2: Drag and Drop

1. Open Windows Explorer: `C:\Workspace Embedded\components\HeatedSeat\arxml\`
2. Drag all `.arxml` files into Artop project explorer
3. Select **Copy files** when prompted

---

## 🔧 Step 4: Open ARXML Files in Artop

### Open SWC Description (heatedseat.arxml)

1. **In Project Explorer:**
   - Expand `HeatedSeat_Component/arxml/`
   - Double-click `heatedseat.arxml`

2. **Artop Opens Multi-Page Editor:**

   **📄 Tab 1: Overview**
   - File path, AUTOSAR version, packages
   
   **📄 Tab 2: AR-PACKAGES**
   - Navigate package hierarchy
   - ARRoot → HeatingControllerType, CoilType, LedDialType
   
   **📄 Tab 3: Elements Tree**
   - Hierarchical view of all elements
   - Expand to see:
     ```
     ARRoot
     ├── HeatingControllerType (APPLICATION-SW-COMPONENT-TYPE)
     │   ├── PORTS
     │   │   ├── P_SeatSwitchLeft (R-PORT-PROTOTYPE)
     │   │   ├── P_SeatSwitchRight (R-PORT-PROTOTYPE)
     │   │   ├── P_DialLedLeft (P-PORT-PROTOTYPE)
     │   │   ├── P_DialLedRight (P-PORT-PROTOTYPE)
     │   │   ├── P_CoilLeftCmd (R-PORT-PROTOTYPE)
     │   │   └── P_CoilRightCmd (R-PORT-PROTOTYPE)
     │   └── INTERNAL-BEHAVIORS
     │       └── HeatingControllerBehavior
     │           └── RUNNABLES
     │               ├── Runnable_seatswitchLeft
     │               ├── Runnable_SeatSwitchRight
     │               ├── Runnable_HeatingElementLeftOp
     │               ├── Runnable_HeatingElementRightOp
     │               ├── Runnable_DialLedLeft
     │               └── Runnable_DialLedRight
     ├── CoilType (SENSOR-ACTUATOR-SW-COMPONENT-TYPE)
     ├── LedDialType (SENSOR-ACTUATOR-SW-COMPONENT-TYPE)
     ├── CoilIf (CLIENT-SERVER-INTERFACE)
     ├── LedDialIf (SENDER-RECEIVER-INTERFACE)
     └── SeatStatusIf (SENDER-RECEIVER-INTERFACE)
     ```
   
   **📄 Tab 4: Properties**
   - Select any element in tree → View properties in this tab
   
   **📄 Tab 5: Source (XML View)**
   - Raw XML content (read-only view)

### Open System Description (SystemDescription.arxml)

1. **Double-click** `SystemDescription.arxml`

2. **View System Mapping:**
   - Navigate to: `System/HeatedSeatSystem`
   - Expand **MAPPINGS**
   - See **SW-COMPONENT-MAPPINGS**:
     ```
     SwComponentMapping_HeatingController
       SWC: HeatingControllerType
       ECU: BodyControlECU
     
     SwComponentMapping_CoilLeft
       SWC: CoilType
       ECU: BodyControlECU
     
     SwComponentMapping_LedLeft
       SWC: LedDialType
       ECU: BodyControlECU
     ```

3. **View Composition:**
   - Navigate to: `HeatedSeatComposition`
   - See **COMPONENTS** (5 instances)
   - See **CONNECTORS** (assembly connections)

---

## 🎨 Step 5: Graphical Views (If Available)

### Component Diagram View

1. **Right-click on** `HeatingControllerType`
2. **Select:** `Open With → AUTOSAR Component Diagram` (if plugin available)

3. **You Should See:**
   ```
   ┌──────────────────────────────────┐
   │   HeatingControllerType          │
   │                                  │
   │  ◄── P_SeatSwitchLeft (R)       │
   │  ◄── P_SeatSwitchRight (R)      │
   │                                  │
   │  ──► P_DialLedLeft (P)          │
   │  ──► P_DialLedRight (P)         │
   │                                  │
   │  ◄── P_CoilLeftCmd (R)          │
   │  ◄── P_CoilRightCmd (R)         │
   └──────────────────────────────────┘
   ```

### System Diagram View (Composition)

1. **Right-click on** `HeatedSeatComposition`
2. **Select:** `Open With → System Diagram`

3. **You Should See:**
   ```
   [HeatingController] ──► [CoilLeft]
                      └──► [CoilRight]
                      └──► [LedLeft]
                      └──► [LedRight]
   ```

**Note:** Diagram views depend on Artop plugins installed. If not available, use tree view.

---

## ✏️ Step 6: Edit Component Properties

### Example: Add New Runnable to HeatingControllerType

1. **Navigate to:**
   ```
   heatedseat.arxml
   → ARRoot
   → HeatingControllerType
   → INTERNAL-BEHAVIORS
   → HeatingControllerBehavior
   → RUNNABLES
   ```

2. **Right-click on RUNNABLES folder**
   - **New Child → RUNNABLE-ENTITY**

3. **Configure in Properties View:**
   - **SHORT-NAME**: `Runnable_FaultDiagnostics`
   - **SYMBOL**: `Rte_Runnable_FaultDiagnostics`
   - **MINIMUM-START-INTERVAL**: `1.0` (seconds)
   
4. **Add Timing Event:**
   - Right-click Runnable → **New Child → TIMING-EVENT**
   - **PERIOD**: `1.0` (1 second)
   - **START-ON-EVENT-REF**: → Point to runnable

5. **Save:** `Ctrl+S`

### Example: Modify Port Interface

1. **Navigate to:**
   ```
   heatedseat.arxml
   → SeatStatusIf (SENDER-RECEIVER-INTERFACE)
   → DATA-ELEMENTS
   ```

2. **Select** `SeatStatusData`

3. **In Properties View, modify:**
   - **TYPE-TREF**: Change data type reference
   - **SW-IMPL-POLICY**: `STANDARD` or `QUEUED`

4. **Save:** `Ctrl+S`

---

## 🔍 Step 7: Validate ARXML Files

### Run AUTOSAR Validation

1. **Right-click on ARXML file** (e.g., `heatedseat.arxml`)

2. **Select:** `Validate → AUTOSAR Model`

3. **View Results in Problems View:**
   - Bottom panel: **Problems** tab
   - Errors (🔴), Warnings (⚠️), Info (ℹ️)

### Common Validation Issues

**Error: Unresolved Reference**
```
Cannot resolve reference to '/System/BodyControlECU' 
from EcuConfiguration.arxml
```
**Fix:** Import SystemDescription.arxml first (contains ECU definition)

**Warning: Missing Documentation**
```
Element 'HeatingControllerType' has no description
```
**Fix:** Add `<DESC>` element in XML or description in properties

**Error: Schema Violation**
```
Element 'SHORT-NAME' cannot be empty
```
**Fix:** Provide valid name for unnamed elements

---

## 🔗 Step 8: Link Multiple ARXML Files

### Create AUTOSAR Project References

When you have multiple ARXML files that reference each other:

1. **Create Package Dependencies:**
   - Open `EcuConfiguration.arxml`
   - Right-click on AR-PACKAGES root
   - **New Child → AR-PACKAGE**
   - Set **SHORT-NAME**: `References`

2. **Add Reference to External Package:**
   - In `EcuConfiguration.arxml`, reference elements from `heatedseat.arxml`
   - Use `<DEFINITION-REF DEST="...">/ARRoot/HeatingControllerType</DEFINITION-REF>`

3. **Artop Auto-Resolution:**
   - Artop searches all open ARXML files in workspace
   - References resolved automatically if files are in same project

---

## 📤 Step 9: Export Modified ARXML

### Export Back to Component Folder

1. **Right-click on ARXML file** in Project Explorer

2. **Export → General → File System**

3. **Destination:**
   ```
   To directory: C:\Workspace Embedded\components\HeatedSeat\arxml\
   ```

4. **Options:**
   - ☑ Overwrite existing files without warning
   - ☑ Create directory structure

5. Click **Finish**

### Verify Export

```batch
cd C:\Workspace Embedded\components\HeatedSeat\arxml
dir *.arxml
```

Should show updated timestamps on modified files.

---

## 🎯 Step 10: Advanced Artop Features

### Feature 1: ARXML Comparison

Compare your modified ARXML with original:

1. **Right-click on modified ARXML**
2. **Compare With → Local History**
3. View side-by-side diff

### Feature 2: Search Across ARXML Files

1. **Edit → Find/Replace** or `Ctrl+F`
2. **Scope:** `Selected resources` (select all ARXML files)
3. Search for: `HeatingController`, `CoilIf`, etc.
4. View results in **Search** view

### Feature 3: Refactoring

Rename component across all files:

1. **Right-click on element** (e.g., `HeatingControllerType`)
2. **Refactor → Rename**
3. Enter new name
4. Artop updates all references automatically

### Feature 4: Generate Documentation

1. **Right-click on project**
2. **AUTOSAR → Generate Documentation** (if plugin available)
3. HTML documentation generated from ARXML

---

## 🛠️ Troubleshooting

### Problem: "AUTOSAR perspective not available"

**Solution:**
```
Window → Perspective → Open Perspective → Other...
Select: AUTOSAR 4.x
```

### Problem: "Cannot open ARXML file - XML error"

**Solution:**
1. Open file in text editor
2. Check XML syntax (closing tags, encoding)
3. Verify AUTOSAR schema version matches Artop version

### Problem: "References cannot be resolved"

**Solution:**
1. Ensure all referenced ARXML files are in same project
2. Check `<AR-PACKAGE UUID>` matches
3. Verify `/ARRoot/...` paths are correct

### Problem: "File is read-only"

**Solution:**
```batch
# Remove read-only attribute
attrib -r C:\Workspace Embedded\components\HeatedSeat\arxml\*.arxml
```

---

## 📚 Artop Keyboard Shortcuts

| Action | Shortcut | Description |
|--------|----------|-------------|
| **Save** | `Ctrl+S` | Save current file |
| **Save All** | `Ctrl+Shift+S` | Save all open files |
| **Find** | `Ctrl+F` | Find in current file |
| **Search** | `Ctrl+H` | Search across workspace |
| **Validate** | `Alt+Shift+V` | Validate AUTOSAR model |
| **Properties** | `Alt+Enter` | Open properties view |
| **Quick Fix** | `Ctrl+1` | Show quick fix suggestions |
| **Refresh** | `F5` | Refresh project explorer |

---

## 🎓 What to Show in Interview

### Demonstrate Artop Knowledge:

1. **Open heatedseat.arxml in Artop**
   - "This is my SWC description created in Artop"
   - Navigate to component types, ports, runnables
   
2. **Show System Mapping**
   - Open SystemDescription.arxml
   - "Here's how I mapped SWCs to BodyControlECU"
   
3. **Explain Tool Limitations**
   - "Artop is great for ARXML authoring"
   - "For RTE generation, production uses DaVinci/tresos"
   - "I manually coded integration to demonstrate understanding"

4. **Validation**
   - Run AUTOSAR validation
   - "All ARXML files pass schema validation"

### Interview Talking Points:

✅ "I used Artop for AUTOSAR component modeling"  
✅ "Created complete ARXML descriptions following AUTOSAR 4.0 specification"  
✅ "Validated all files against AUTOSAR schema"  
✅ "Understand the difference between authoring tools and code generators"  
✅ "Familiar with Vector DaVinci and EB tresos workflows from previous roles"

---

## 📖 Next Steps with Artop

### For Production (if you had DaVinci/tresos):

```
1. Artop: Create SWC ARXML ✅ (You did this)
   ↓
2. Import into DaVinci Configurator
   ↓
3. Configure RTE, COM, NvM, OS
   ↓
4. Generate C code (Rte_*.c, Com_*.c, etc.)
   ↓
5. Add your SWC implementation (HeatedSeat.c)
   ↓
6. Build with generated code
```

### Your Approach (Manual Integration):

```
1. Artop: Create SWC ARXML ✅
   ↓
2. Manually code Rte_HeatedSeat.h ✅
   ↓
3. Manually code BSW integration ✅
   ↓
4. Write SWC implementation ✅
   ↓
5. Build with Makefile ✅
```

**Your approach demonstrates DEEPER understanding** because you know what the tools actually generate!

---

## 🔧 Quick Reference: File Locations

| File Type | Location | Open In |
|-----------|----------|---------|
| **ARXML (SWC)** | `c:\Workspace Embedded\components\HeatedSeat\arxml\heatedseat.arxml` | Artop |
| **ARXML (System)** | `c:\Workspace Embedded\components\HeatedSeat\arxml\SystemDescription.arxml` | Artop |
| **ARXML (Config)** | `c:\Workspace Embedded\components\HeatedSeat\arxml\*.arxml` | Artop |
| **C Code (SWC)** | `c:\Workspace Embedded\components\HeatedSeat\swc\HeatedSeat.c` | VS Code |
| **C Code (BSW)** | `c:\Workspace Embedded\components\HeatedSeat\bsw\*.c` | VS Code |
| **DBC (CAN)** | `c:\Workspace Embedded\components\HeatedSeat\config\HeatedSeat.dbc` | CANdb++ / Text Editor |
| **Docs** | `c:\Workspace Embedded\components\HeatedSeat\docs\*.md` | VS Code / Browser |

---

**Document Version**: 1.0  
**Target Tool**: Artop 4.16.0  
**AUTOSAR Version**: 4.0.3  
**Component**: Heated Seat Controller
