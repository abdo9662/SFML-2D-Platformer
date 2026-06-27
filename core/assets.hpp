#pragma once
#include <string>

namespace Assets {

    const std::string ROOT = "assets/";

    // ── AUDIO ─────────────────────────
    namespace Audio {
        const std::string MENU   = ROOT + "audio/menu.ogg";

        const std::string LEVEL1 = ROOT + "audio/level1.ogg";
        const std::string LEVEL2 = ROOT + "audio/level2.ogg";
        const std::string LEVEL3 = ROOT + "audio/level3.ogg";
        const std::string LEVEL4 = ROOT + "audio/level4.ogg";

        const std::string BOSS   = ROOT + "audio/level5boss.ogg";

        const std::string JUMP   = ROOT + "audio/jump.wav";
        const std::string DAMAGE = ROOT + "audio/damage.wav";
        const std::string KEY    = ROOT + "audio/key.wav";
        const std::string LOST   = ROOT + "audio/lostlevel.ogg";
        const std::string PASS   = ROOT + "audio/passlevel.ogg";
        const std::string BOSS_DEFEAT = ROOT + "audio/bossdefeat.ogg";
    }

    // ── BACKGROUNDS ───────────────────
    namespace Background {

        namespace Level1 {
            const std::string BG  = ROOT + "backgrounds/level1/bg.png";
            const std::string MID = ROOT + "backgrounds/level1/mid.png";
            const std::string FG  = ROOT + "backgrounds/level1/fg.png";
        }

        namespace Level2 {
            const std::string BG  = ROOT + "backgrounds/level2/bg.png";
            const std::string MID = ROOT + "backgrounds/level2/mid.png";
            const std::string FG  = ROOT + "backgrounds/level2/fg.png";
        }

        namespace Level3 {
            const std::string BG  = ROOT + "backgrounds/level3/bg.png";
            const std::string MID = ROOT + "backgrounds/level3/mid.png";
            const std::string FG  = ROOT + "backgrounds/level3/fg.png";
        }

        namespace Level4 {
            const std::string BG  = ROOT + "backgrounds/level4/bg.png";
            const std::string MID = ROOT + "backgrounds/level4/mid.png";
            const std::string FG  = ROOT + "backgrounds/level4/fg.png";
        }

        namespace Boss {
            const std::string BG  = ROOT + "backgrounds/boss/bg.png";
            const std::string MID = ROOT + "backgrounds/boss/mid.png";
            const std::string FG  = ROOT + "backgrounds/boss/fg.png";
        }
    }

    // ── SPRITES ───────────────────────
    namespace Sprites {
        const std::string PLAYER_SHEET = ROOT + "player_sheet.png";
        const std::string HOME_BG      = ROOT + "home_bg.png";
    }
}
