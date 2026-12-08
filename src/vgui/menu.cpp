#include "menu.h"

Menu::Menu(MenuClass mc, Renderer *r, SoundSystem *snd, GamePlayState *gps)
    : SecondaryActivity(r, snd, gps) {
    for (int i = 0; i < 16; i++) {
        elements[i] = nullptr;
    }

    panel = new Panel(r, 300, 200);

    switch (mc) {
    case MAIN_MENU: {
        Text *t1 = new Text("Lumina Engine Demo", SYSTEX_FONT_BOLD);
        Button *b1 = new Button("New Game", "resume", SYSTEX_FONT_REG);
        Button *b2 = new Button("Quit", "quit", SYSTEX_FONT_REG);

        b1->addLowerElement(b2);
        b2->addUpperElement(b1);

        panel->addElement(t1, 4, 4);
        panel->addElement(b1, 4, 34);
        panel->addElement(b2, 4, 54);

        b1->startFocus();

        elements[0] = b1;
        elements[1] = b2;
        break;
    }
    case PAUSE_MENU: {
        Button *b1 = new Button("Resume", "resume", SYSTEX_FONT_REG);
        Button *b2 = new Button("Quit", "quit", SYSTEX_FONT_REG);

        b1->addLowerElement(b2);
        b2->addUpperElement(b1);

        panel->addElement(b1, 4, 4);
        panel->addElement(b2, 4, 24);

        b1->startFocus();

        elements[0] = b1;
        elements[1] = b2;
        break;
    }
    case DEFEAT_MENU: {
        Text *t1 = new Text("Game Over", SYSTEX_FONT_BOLD);
        Button *b1 = new Button("Restart", "restart", SYSTEX_FONT_REG);
        Button *b2 = new Button("Quit", "quit", SYSTEX_FONT_REG);

        b1->addLowerElement(b2);
        b2->addUpperElement(b1);

        panel->addElement(t1, 4, 4);
        panel->addElement(b1, 4, 34);
        panel->addElement(b2, 4, 54);

        b1->startFocus();

        elements[0] = b1;
        elements[1] = b2;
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

void Menu::OnButtonStart() {
    soundSystem->playSFX(SYSSND_UI_CLICK);
    gps->RequestSwitchState(WORLD);
}

void Menu::OnButtonA() {
    Button *selB = dynamic_cast<Button *>(panel->focusedElement());

    if (selB != nullptr) {
        if (selB->CompareTag("resume") == 0) {
            soundSystem->playSFX(SYSSND_UI_CLICK);
            gps->RequestSwitchState(WORLD);
        } else if (selB->CompareTag("quit") == 0) {
            soundSystem->playSFX(SYSSND_UI_CLICK);
            gps->RequestSwitchState(EXIT);
        }
    }
}

void Menu::OnButtonB() { OnButtonStart(); }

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
