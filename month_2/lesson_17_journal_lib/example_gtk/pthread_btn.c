#include <gtk/gtk.h>
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

// gcc $(pkg-config --cflags gtk4) pthread_btn.c $(pkg-config --libs gtk4) -o thread_gui -lpthread

static int thread_counter = 0;

static void *thread_function(void *data) {
    long thread_num = (long)data;

    for (int i = 1; i <= 10; i++) {
        printf("Поток #%ld: шаг %d\n", thread_num, i);
        fflush(stdout);
        sleep(1);
    }
    return NULL;
}

static void on_button_clicked(GtkWidget *widget, gpointer data) {
    pthread_t thread;
    long num;

    thread_counter++;
    num = (long)thread_counter;

    if (pthread_create(&thread, NULL, thread_function, (void *)num) != 0) {
        g_print("Ошибка создания потока\n");
        return;
    }
    pthread_detach(thread);
}

static void on_activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window;
    GtkWidget *button;

    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Многопоточная программа");
    gtk_window_set_default_size(GTK_WINDOW(window), 300, 200);

    button = gtk_button_new_with_label("Запустить поток");
    g_signal_connect(button, "clicked", G_CALLBACK(on_button_clicked), NULL);
    gtk_window_set_child(GTK_WINDOW(window), button);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char *argv[]) {
    GtkApplication *app;
    int status;

    app = gtk_application_new("org.example.threadgui", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);

    status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);
    return status;
}
