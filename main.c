#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>

int main() {
    // --- Initialisation
    srand(time(NULL));
    assert(al_init());
    assert(al_install_keyboard());
    assert(al_install_mouse());
    assert(al_init_image_addon());
    assert(al_init_font_addon());
    assert(al_init_ttf_addon());

    // --- Couleurs
    ALLEGRO_COLOR rouge = al_map_rgb(255,0,0);
    ALLEGRO_COLOR aleatoire;

    // --- Images
    ALLEGRO_BITMAP* fond  = al_load_bitmap("../assets/Paris.png");

    // --- Polices
    ALLEGRO_FONT*  monogram = al_load_ttf_font("../assets/monogram.ttf",60, ALLEGRO_ALIGN_LEFT);

    // --- Fenetre
    al_set_new_display_flags(ALLEGRO_RESIZABLE);
    ALLEGRO_DISPLAY* fenetre = al_create_display(1200, 1000);
    al_set_window_title(fenetre, "ECE LYON");
    al_clear_to_color(rouge);

    // --- Timer (metronome)
    ALLEGRO_TIMER* tictac = al_create_timer(1.0/24.0);
    al_start_timer(tictac);

    /// --- Creation de file d'événements
    ALLEGRO_EVENT_QUEUE* fifo = al_create_event_queue();
    al_register_event_source(fifo, al_get_display_event_source(fenetre));
    al_register_event_source(fifo, al_get_keyboard_event_source());
    al_register_event_source(fifo, al_get_mouse_event_source());
    al_register_event_source(fifo, al_get_timer_event_source(tictac));

    // --- Premier affichage
                al_draw_bitmap(fond,0,0,0);
    al_flip_display();

    // --- Boucle d'événements
    int fini = 0;
    ALLEGRO_EVENT event;
    while (!fini) {
        // --- Piocher des événements
        al_wait_for_event(fifo, &event);

        // --- Switch sur le type des événements
        switch (event.type) {
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                fini = 1;
                break;
            case ALLEGRO_EVENT_KEY_DOWN:
                if (event.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                    fini =1;
                }
                break;
            case ALLEGRO_EVENT_TIMER:
                al_draw_bitmap(fond,0,0,0);
                al_draw_text(monogram,rouge,500, 500, ALLEGRO_ALIGN_LEFT,"BON WEEKEND !!");
                al_flip_display();
                break;
            case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN:
                aleatoire = al_map_rgb(rand()%256,rand()%256,rand()%256);
                al_clear_to_color(aleatoire);
                break;
            default:
                printf(" Le type %d n'est pas géré.\n", event.type);
        }
    }

    // --- Liberation
    al_destroy_display(fenetre);
    al_destroy_event_queue(fifo);
    al_destroy_bitmap(fond);

    return 0;

}