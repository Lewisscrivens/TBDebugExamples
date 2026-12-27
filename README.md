<div align="center">

# Debug Toolbox Example Project

![UE Version](https://img.shields.io/badge/UE-5.9-blue)
![GitHub issues](https://img.shields.io/github/issues/Lewisscrivens/TBDebugExamples)
![GitHub discussions](https://img.shields.io/github/discussions/Lewisscrivens/TBDebugExamples)

</div>
<br>

An example project showcasing how to use and extend the [TBDebug](https://github.com/Lewisscrivens/TBDebug) plugin.

It has a couple of levels to try the debugger in, and an enemy with its own windows, menu items and graph to show how to debug your own game.

<p>&nbsp;</p>

## 📄 Table of Contents

- [Preview](#-preview)
- [Requirements](#-requirements)
- [Getting Started](#-getting-started)
    - [Controls](#controls)
    - [Trying the Examples](#trying-the-examples)
- [Code Examples](#-code-examples)
    - [Windows](#windows)
    - [Menu Items](#menu-items)
    - [Modules](#modules)
- [Example Content](#-example-content)
- [Commands](#-commands)
- [TBDebug Plugin](#-tbdebug-plugin)

<p>&nbsp;</p>

## 👀 Preview

<img width="2962" height="1451" alt="image" src="https://github.com/user-attachments/assets/27f749e2-d6bd-4a5e-9237-88237a9eb33c" />

<p>&nbsp;</p>

## 💻 Requirements

- Unreal Engine **5.9** or greater. (There may be older versions but I only support the last 2 releases!)
- Visual Studio or Rider with the C++ tools for Unreal Engine, as the project has to be compiled.
- The [TBDebug](https://github.com/Lewisscrivens/TBDebug) and [TBImGui](https://github.com/Lewisscrivens/TBImGui) plugins, which are included as submodules.

<p>&nbsp;</p>

## 🚀 Getting Started

1. Clone the project along with its plugins:

```bash
git clone --recurse-submodules https://github.com/Lewisscrivens/TBDebugExamples.git
```

2. Open `TBDebugExamples.uproject` and let it build the missing modules, or generate the project files and build it from your IDE.

3. Press play in editor and use the `F6` or `Gamepad Special Left` key to open the debugger.

> [!TIP]
> If you have already cloned the project and the `Plugins` folders are empty, run `git submodule update --init` to update them.

### Controls

| Action                 | Keyboard & Mouse    | Gamepad                |
|------------------------|---------------------|------------------------|
| **Move**               | `W` `A` `S` `D`     | `Left stick`           |
| **Look**               | `Mouse`             | `Right stick`          |
| **Jump**               | `Space`             | `Bottom face button`   |
| **Fire a physics box** | `Left mouse button` | `Right trigger`        |
| **Open the debugger**  | `F6`                | `Gamepad special left` |

### Trying the Examples

1. Open the **Examples** menu and press **Spawn Enemies**. They follow you when they can see you.
2. Open **Examples > Enemies** and drag one of the health bars to change it.
3. Press an enemy's name to open its own window, then press **Watch Health** in the **Enemy** tab to record it.
4. Turn on **Draw Enemy Sight** to see which of the enemies can see you.
5. Open the **Graph** window and pick **Examples > Combat**, then fire some boxes at the enemies.
6. Open **Examples > Player History** and walk around to see where you have been.

> [!NOTE]
> The enemies aren't replicated, so use standalone or the host when playing with multiple players.

<p>&nbsp;</p>

## 🧩 Code Examples

Each of these goes with a section in TBDebug's [Extending](https://github.com/Lewisscrivens/TBDebug#-extending) documentation.

| Example            | Description                                                                              | Where                                                                                           |
|--------------------|------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------|
| **Custom Windows** | Windows that are found and added to the menu bar automatically.                          | [TBDebugExamplesWindows](Source/TBDebugExamplesDebug/Private/TBDebugExamplesWindows.cpp)        |
| **Object Windows** | An extra tab in the window that opens for an enemy.                                      | [TBDebugExamplesWindows](Source/TBDebugExamplesDebug/Private/TBDebugExamplesWindows.cpp)        |
| **Watches**        | Watching and recording a property from code.                                             | [TBDebugExamplesWindows](Source/TBDebugExamplesDebug/Private/TBDebugExamplesWindows.cpp)        |
| **Menu Items**     | Buttons and on/off options in the menu bar.                                              | [TBDebugExamplesSubsystem](Source/TBDebugExamplesDebug/Private/TBDebugExamplesSubsystem.cpp)    |
| **Graphs**         | The number of enemies and the damage they take, plotted in the Graph window.             | [TBDebugExamplesSubsystem](Source/TBDebugExamplesDebug/Private/TBDebugExamplesSubsystem.cpp)    |
| **Custom Types**   | A health struct drawn as a bar you can drag, everywhere the debugger shows it.           | [TBDebugExamplesDebug](Source/TBDebugExamplesDebug/Private/TBDebugExamplesDebug.cpp)            |
| **Debug Drawing**  | The enemy's line of sight, wrapped in `WITH_TB_DEBUG_DRAW` to keep it out of Shipping.   | [TBDebugExamplesEnemy](Source/TBDebugExamples/Private/TBDebugExamplesEnemy.cpp)                 |

### Windows

| Example Window                            | Description                                                                               |
|-------------------------------------------|-------------------------------------------------------------------------------------------|
| **UTBDebugExamplesWindow_Enemies**        | Every enemy in the level with its health and distance, and buttons to heal and kill it.   |
| **UTBDebugExamplesWindow_Enemy**          | Object window for an enemy, with an additional tab for its health and settings.           |
| **UTBDebugExamplesWindow_PlayerHistory**  | ImPlot3D example of a live 3D trail of the player's location history.                     |

### Menu Items

| Menu Item              | Description                                                              |
|------------------------|--------------------------------------------------------------------------|
| **Spawn Enemies**      | Spawn a ring of enemies around the player.                               |
| **Kill All Enemies**   | Kill every enemy in the level.                                           |
| **Invincible Enemies** | Stop enemies from taking damage.                                         |
| **Draw Enemy Sight**   | Draw a line from each enemy to the player, red when the enemy sees them. |

### Modules

The debug code is in its own module, which is how I recommend setting up your own project:

| Module                    | Description                                                                                                |
|---------------------------|------------------------------------------------------------------------------------------------------------|
| **TBDebugExamples**       | The game code. Only uses `TBDebugDraw`, so it can be built for Shipping.                                   |
| **TBDebugExamplesDebug**  | The windows, menu items, graph and custom type. Uses `TBDebug`, so it's left out of Shipping builds.       |
| **TBDebugExamplesEditor** | Empty editor module.                                                                                       |

<p>&nbsp;</p>

## 🎮 Example Content

There's also some content to look at with the windows that come with TBDebug:

| Content                                               | Try It With                                                         |
|-------------------------------------------------------|---------------------------------------------------------------------|
| `L_Playground`                                        | The default level, for any of the windows.                          |
| `L_WorldPartition_Playground`                         | The World Partition grid in the **World** window, and the **Map**.  |
| Data tables, a curve table and a data registry        | The **Data** window.                                                |
| Input actions and a mapping context                   | The **Input** window.                                               |
| Ambient, jump and box impact sounds                   | The **Audio** window.                                               |
| Physics boxes                                         | Physics bodies in the **World** window, and the **Collision** window. |

<p>&nbsp;</p>

## 📟 Commands

| Command                            | Description                                                                                        |
|------------------------------------|----------------------------------------------------------------------------------------------------|
| `TB.DebugExamples.DrawEnemySight`  | Draw a line from each enemy to the player. Args: [0/1], e.g. `TB.DebugExamples.DrawEnemySight 1`   |

The debugger's own commands, such as `TB.Debug.Show`, are listed in the [TBDebug](https://github.com/Lewisscrivens/TBDebug#-commands) readme.

<p>&nbsp;</p>

## 📦 TBDebug Plugin

This project is built around the **TBDebug** plugin.

If you are looking for plugin instructions or documentation; see [TBDebug](https://github.com/Lewisscrivens/TBDebug).
