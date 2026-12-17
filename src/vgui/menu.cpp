#include "menu.h"
#include "common/types.h"
#include "sound/soundsystem.h"
#include <common/utils.h>

Menu::Menu(MenuClass mc, Renderer *r, SoundSystem *snd, GamePlayState *gps)
    : SecondaryActivity(r, snd, gps) {
    for (int i = 0; i < 16; i++) {
        elements[i] = nullptr;
    }

    panel = new Panel(r, 300, 200);

    switch (mc) {
    case MAIN_MENU: {
        gps->prevMenu = NO_MENU;
        Text *t1 = new Text("Lumina Engine Demo", SYSTEX_FONT_BOLD);
        Button *b1 = new Button("New Game", "resume", SYSTEX_FONT_REG);
        Button *b2 = new Button("Load Game", "load_game", SYSTEX_FONT_REG);
        Button *b3 = new Button("Quit Game", "quit", SYSTEX_FONT_REG);

        b1->addLowerElement(b2);

        b2->addUpperElement(b1);
        b2->addLowerElement(b3);

        b3->addUpperElement(b2);

        panel->addElement(t1, 4, 4);
        panel->addElement(b1, 4, 34);
        panel->addElement(b2, 4, 54);
        panel->addElement(b3, 4, 74);

        b1->startFocus();
        break;
    }
    case PAUSE_MENU: {
        gps->prevMenu = NO_MENU_RETURNTOWORLD;
        Button *b1 = new Button("Resume", "resume", SYSTEX_FONT_REG);
        Button *b2 = new Button("Save Game", "save_game", SYSTEX_FONT_REG);
        Button *b3 = new Button("Quit Game", "quit", SYSTEX_FONT_REG);

        b1->addLowerElement(b2);

        b2->addUpperElement(b1);
        b2->addLowerElement(b3);

        b3->addUpperElement(b2);

        panel->addElement(b1, 4, 4);
        panel->addElement(b2, 4, 24);
        panel->addElement(b3, 4, 44);

        b1->startFocus();
        break;
    }
    case MENU_LOAD_GAME:
    case MENU_SAVE_GAME: {
        Button *b1 = new Button("Slot 1", "slot1", SYSTEX_FONT_REG);
        Button *b2 = new Button("Slot 2", "slot2", SYSTEX_FONT_REG);
        Button *b3 = new Button("Slot 3", "slot3", SYSTEX_FONT_REG);
        Button *b4 = new Button("Slot 4", "slot4", SYSTEX_FONT_REG);
        Button *b5 = new Button("Slot 5", "slot5", SYSTEX_FONT_REG);
        Button *bc = new Button("Cancel", "cancel", SYSTEX_FONT_REG);

        b1->addLowerElement(b2);

        b2->addLowerElement(b3);
        b2->addUpperElement(b1);

        b3->addLowerElement(b4);
        b3->addUpperElement(b2);

        b4->addLowerElement(b5);
        b4->addUpperElement(b3);

        b5->addLowerElement(bc);
        b5->addUpperElement(b4);

        bc->addUpperElement(b5);

        if (mc == MENU_LOAD_GAME){
            if (!LuminaUtils::saveSlotExists(1)) b1->SetText("<i>Empty</>");
            if (!LuminaUtils::saveSlotExists(2)) b2->SetText("<i>Empty</>");
            if (!LuminaUtils::saveSlotExists(3)) b3->SetText("<i>Empty</>");
            if (!LuminaUtils::saveSlotExists(4)) b4->SetText("<i>Empty</>");
            if (!LuminaUtils::saveSlotExists(5)) b5->SetText("<i>Empty</>");
        }

        panel->addElement(b1, 4, 4);
        panel->addElement(b2, 4, 24);
        panel->addElement(b3, 4, 44);
        panel->addElement(b4, 4, 64);
        panel->addElement(b5, 4, 84);
        panel->addElement(bc, 4, 104);

        b1->startFocus();
        break;
    }
    case DEFEAT_MENU: {
        gps->prevMenu = NO_MENU;
        Text *t1 = new Text("Game Over", SYSTEX_FONT_BOLD);
        Button *b1 = new Button("Restart", "restart", SYSTEX_FONT_REG);
        Button *b2 = new Button("Quit", "quit", SYSTEX_FONT_REG);

        b1->addLowerElement(b2);
        b2->addUpperElement(b1);

        panel->addElement(t1, 4, 4);
        panel->addElement(b1, 4, 34);
        panel->addElement(b2, 4, 54);

        b1->startFocus();
        break;
    }
    case LUA_MENU:
        break;
    default:
        break;
    }
}

Menu::Menu(MenuClass mc, char const *lua, Renderer *r, SoundSystem *snd,
           GamePlayState *gps)
    : SecondaryActivity(r, snd, gps) {
    if (mc == LUA_MENU) {
        for (int i = 0; i < 16; i++) {
            elements[i] = nullptr;
        }
        panel = new Panel(r, 300, 200);
    } else {
        Menu(mc, r, snd, gps);
    }
}

Menu::~Menu() {
    panel->destroy();
    delete panel;
}

void Menu::render() { panel->Render(); }

void Menu::OnButtonStart() {}

void Menu::OnButtonA() {
    Button *selB = dynamic_cast<Button *>(panel->focusedElement());

    if (selB != nullptr) {
        if (gps->activeMenu == MAIN_MENU || gps->activeMenu == PAUSE_MENU)
            soundSystem->playSFX(SYSSND_UI_CLICK);

        if (gps->activeMenu == DEFEAT_MENU)
            soundSystem->playSFX(SYSSND_UI_SAVELOAD);

        if (selB->CompareTag("resume") == 0) {
            gps->RequestSwitchState(WORLD);
        } else if (selB->CompareTag("cancel") == 0) {
            gps->RequestStartMenu(gps->prevMenu);
        } else if (selB->CompareTag("save_game") == 0) {
            gps->prevMenu = gps->activeMenu;
            gps->RequestStartMenu(MENU_SAVE_GAME);
        } else if (selB->CompareTag("load_game") == 0) {
            gps->prevMenu = gps->activeMenu;
            gps->RequestStartMenu(MENU_LOAD_GAME);
        } else if (selB->CompareTag("quit") == 0) {
            gps->RequestSwitchState(EXIT);
        } else if (selB->CompareTag("restart") == 0) {
            gps->ResetGame();
        } else {
            switch (gps->activeMenu) {
            case MENU_LOAD_GAME: {
                int slot = getSlotFromTag(selB);
                if (gps->LoadFromFile(slot) == 0) {
                    soundSystem->playSFX(SYSSND_UI_SAVELOAD);
                    gps->RequestSwitchState(WORLD);
                } else {
                    soundSystem->playSFX(SYSSND_UI_ERROR);
                }
                break;
            }
            case MENU_SAVE_GAME: {
                int slot = getSlotFromTag(selB);
                if (gps->SaveToFile(slot) == 0) {
                    soundSystem->playSFX(SYSSND_UI_SAVELOAD);
                    gps->RequestStartMenu(gps->prevMenu);
                } else {
                    soundSystem->playSFX(SYSSND_UI_ERROR);
                }
                break;
            }
            default:
                break;
            }
        }
    }
}

void Menu::OnButtonB() {
    if (gps->prevMenu != gps->activeMenu && gps->prevMenu != NO_MENU &&
        gps->prevMenu != NO_MENU_RETURNTOWORLD) {
        // TODO add cancel sound effect
        gps->RequestStartMenu(gps->prevMenu);
    }
}

void Menu::OnButtonUp() {
    if (panel->focusedElement() != nullptr) {
        if (panel->focusedElement()->giveFocusUp())
            soundSystem->playSFX(SYSSND_UI_HOVER);
    }
}

void Menu::OnButtonDown() {
    if (panel->focusedElement() != nullptr) {
        if (panel->focusedElement()->giveFocusDown())
            soundSystem->playSFX(SYSSND_UI_HOVER);
    }
}

void Menu::OnButtonLeft() {}

void Menu::OnButtonRight() {}

int Menu::getSlotFromTag(Button *btn) {
    if (btn->CompareTag("slot1") == 0)
        return 1;
    if (btn->CompareTag("slot2") == 0)
        return 2;
    if (btn->CompareTag("slot3") == 0)
        return 3;
    if (btn->CompareTag("slot4") == 0)
        return 4;
    if (btn->CompareTag("slot5") == 0)
        return 5;

    return -1;
}
