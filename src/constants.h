#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <QDir>
#include <QStandardPaths>
#include <QStringList>

const QString version = "v1.5.0";

const QString LAUNCHER_REPO = "https://github.com/andrikpowell/nyan-launcher";
const QString LAUNCHER_API = "https://api.github.com/repos/andrikpowell/nyan-launcher/releases/latest";
const QString LAUNCHER_UPDATER = "https://raw.githubusercontent.com/andrikpowell/nyan-launcher/refs/heads/master/updater/updater.json";

const QString GAME_REPO = "https://github.com/andrikpowell/nyan-doom";
const QString GAME_API = "https://api.github.com/repos/andrikpowell/nyan-doom/releases/latest";
const QString GAME_UPDATER_MACOS = "https://raw.githubusercontent.com/andrikpowell/nyan-launcher/refs/heads/master/updater/nyan-updater-macos.sh";
const QString GAME_UPDATER_WINDOWS = "https://raw.githubusercontent.com/andrikpowell/nyan-launcher/refs/heads/master/updater/nyan-updater-windows.bat";

#if defined Q_OS_WIN
const QChar FOLDER_SEPARATOR = '\\';
#else
const QChar FOLDER_SEPARATOR = '/';
#endif

extern QString gameName;
extern QString datafolder;
extern QString launcherfolder;

const QStringList exmxIWADS = {"doom",    "doom1",    "doomu",  "bfgdoom",
                               "freedoom", "freedoom1",
                               "heretic", "heretic1",
                               "chex",    "chex3v",
                               "rekkrsa"};

const QStringList mapxxIWADS = {"doom2", "doom2f",  "bfgdoom2",
                                "freedoom2",  "freedm",
                                "tnt",   "plutonia",
                                "chex3d2", "hexen",
                                "hacx"};

const QStringList exmxIWAD_NICENAMES = {"Doom",    "Doom (Shareware)",    "Ultimate Doom", "Doom (BFG)",
                                        "Freedoom", "Freedoom",
                                        "Heretic", "Heretic (Shareware)",
                                        "Chex",  "Chex 3",
                                        "REKKR"};

const QStringList mapxxIWAD_NICENAMES = {"Doom II", "Doom II (French)", "Doom II (BFG)",
                                         "Freedoom II", "FreeDM",
                                         "TNT",   "Plutonia",
                                         "Chex 3 (Modding)", "Hexen",
                                         "HACX"};

const QStringList LIMIT_COMPLEVELS = {"Default", "0 - Doom v1.2", "1 - Doom v1.666", "2 - Doom / Doom II", "3 - Ultimate Doom", "4 - Final Doom"};

const QStringList MINIMAL_COMPLEVELS = {"Default", "2 - Doom / Doom II", "3 - Ultimate Doom", "4 - Final Doom", "9 - Boom", "11 - MBF", "21 - MBF 21"};
const QStringList ADV_COMPLEVELS = {"Default", "0 - Doom v1.2", "1 - Doom v1.666", "2 - Doom / Doom II", "3 - Ultimate Doom", "4 - Final Doom", "9 - Boom", "11 - MBF", "21 - MBF 21"};
const QStringList FULL_COMPLEVELS = {"Default", "0 - Doom v1.2", "1 - Doom v1.666", "2 - Doom / Doom II", "3 - Ultimate Doom", "4 - Final Doom", "5 - DOSDoom", "6 - TASDoom", "7 - Boom's comp mode", "8 - Boom v2.01", "9 - Boom", "10 - LxDoom", "11 - MBF", "12 - PrBoom v2.03beta", "13 - PrBoom v2.1.0", "14 - PrBoom v2.1.1 - 2.2.6", "15 - PrBoom v2.3.x", "16 - PrBoom v2.4.0", "17 - Current PrBoom", "21 - MBF 21"};

const QStringList SKILLS_LIST = {"", "ITYTD", "HNTR", "HMP", "UV", "Nightmare!"};

const QString DEFAULT_TOGGLE1TEXT = "Fast Monsters";
const QString DEFAULT_TOGGLE1ARG = "-fast";

const QString DEFAULT_TOGGLE2TEXT = "No Monsters";
const QString DEFAULT_TOGGLE2ARG = "-nomonsters";

const QString DEFAULT_TOGGLE3TEXT = "Respawn Monsters";
const QString DEFAULT_TOGGLE3ARG = "-respawn";

const QString DEFAULT_TOGGLE4TEXT = "Coop Spawns";
const QString DEFAULT_TOGGLE4ARG = "-coop_spawns";

const QString STATE_HEADER = "nyanlauncherstatev2";
const QString HISTORY_HEADER = "nyanlauncherhistoryv2";

void findDataFolder();

#endif // CONSTANTS_H
