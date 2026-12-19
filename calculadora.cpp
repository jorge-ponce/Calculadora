#include <gtk/gtk.h>
#include <string>
#include <sstream>

struct Datos_de_Calculadora {
    GtkWidget *Pantalla;
    double Primer_Numero = 0;
    char Operacion = '\0';
    bool Limpiar = false;
};

static void Boton_de_Numero(GtkWidget *widget, gpointer Datos) {
    Datos_de_Calculadora *Calculadora = static_cast<Datos_de_Calculadora *>(Datos);
    const char *Texto_Boton = gtk_button_get_label(GTK_BUTTON(widget));
    const char *Texto_Actual = gtk_entry_get_text(GTK_ENTRY(Calculadora->Pantalla));

    if (Calculadora->Limpiar || std::string(Texto_Actual) == "0") {
        gtk_entry_set_text(GTK_ENTRY(Calculadora->Pantalla), Texto_Boton);
        Calculadora->Limpiar = false;
    } else {
        std::string Nuevo = std::string(Texto_Actual) + Texto_Boton;
        gtk_entry_set_text(GTK_ENTRY(Calculadora->Pantalla), Nuevo.c_str());
    }
}

static void Boton_de_Operacion(GtkWidget *widget, gpointer Datos) {
    Datos_de_Calculadora *Calculadora = static_cast<Datos_de_Calculadora *>(Datos);
    const char *Texto_Boton = gtk_button_get_label(GTK_BUTTON(widget));
    const char *Texto_Actual = gtk_entry_get_text(GTK_ENTRY(Calculadora->Pantalla));

    Calculadora->Primer_Numero = std::stod(Texto_Actual);
    Calculadora->Operacion = Texto_Boton[0];
    Calculadora->Limpiar = true;
}

static void Calculado(GtkWidget *widget, gpointer Datos) {
    Datos_de_Calculadora *Calculadora = static_cast<Datos_de_Calculadora *>(Datos);
    const char *Texto_Actual = gtk_entry_get_text(GTK_ENTRY(Calculadora->Pantalla));
    double Segundo_Numero = std::stod(Texto_Actual);
    double Resultado = 0;

    switch (Calculadora->Operacion) {
        case '+': Resultado = Calculadora->Primer_Numero + Segundo_Numero; break;
        case '-': Resultado = Calculadora->Primer_Numero - Segundo_Numero; break;
        case '*': Resultado = Calculadora->Primer_Numero * Segundo_Numero; break;
        case '/':
                  if (Segundo_Numero == 0) {
                      gtk_entry_set_text(GTK_ENTRY(Calculadora->Pantalla), "Error");
                      Calculadora->Limpiar = true;
                      return;
                  }
                  Resultado = Calculadora->Primer_Numero / Segundo_Numero;
                  break;
                default:
                  return;
    }

    std::ostringstream ss;
    ss << Resultado;
    gtk_entry_set_text(GTK_ENTRY(Calculadora->Pantalla), ss.str().c_str());
    Calculadora->Operacion = '\0';
    Calculadora->Limpiar = true;
}

static void Limpiando(GtkWidget *widget, gpointer Datos) {
    Datos_de_Calculadora *Calculadora = static_cast<Datos_de_Calculadora *>(Datos);
    gtk_entry_set_text(GTK_ENTRY(Calculadora->Pantalla), "0");
    Calculadora->Primer_Numero = 0;
    Calculadora->Operacion = '\0';
    Calculadora->Limpiar = false;
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    Datos_de_Calculadora Calculadora;

    GtkWidget *Ventana = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(Ventana), "Calculadora - Build 1.0");
    gtk_window_set_default_size(GTK_WINDOW(Ventana), 240, 300);
    gtk_container_set_border_width(GTK_CONTAINER(Ventana), 8);
    g_signal_connect(Ventana, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *Cuadricula = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(Cuadricula), 4);
    gtk_grid_set_column_spacing(GTK_GRID(Cuadricula), 4);
    gtk_grid_set_row_homogeneous(GTK_GRID(Cuadricula), TRUE);
    gtk_grid_set_column_homogeneous(GTK_GRID(Cuadricula), TRUE);
    gtk_container_add(GTK_CONTAINER(Ventana), Cuadricula);

    Calculadora.Pantalla = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(Calculadora.Pantalla), "0");
    gtk_entry_set_alignment(GTK_ENTRY(Calculadora.Pantalla), 1.0);
    gtk_editable_set_editable(GTK_EDITABLE(Calculadora.Pantalla), FALSE);
    gtk_grid_attach(GTK_GRID(Cuadricula), Calculadora.Pantalla, 0, 0, 4, 1);

    const char *Botones[4][4] = {
        {"7", "8", "9", "/"},
        {"4", "5", "6", "*"},
        {"1", "2", "3", "-"},
        {"C", "0", "=", "+"}
    };

for (int Fila = 0; Fila < 4; ++Fila) {
    for (int Columna = 0; Columna < 4; ++Columna) {
        const char *Etiqueta = Botones[Fila][Columna];
        GtkWidget *Boton = gtk_button_new_with_label(Etiqueta);

        if (Etiqueta[0] >= '0' && Etiqueta[0] <= '9') {
            g_signal_connect(Boton, "clicked", G_CALLBACK(Boton_de_Numero), &Calculadora);
        } else if (Etiqueta[0] == 'C') {
            g_signal_connect(Boton, "clicked", G_CALLBACK(Limpiando), &Calculadora);
        } else if (Etiqueta[0] == '=') {
            g_signal_connect(Boton, "clicked", G_CALLBACK(Calculado), &Calculadora);
        } else {
            g_signal_connect(Boton, "clicked", G_CALLBACK(Boton_de_Operacion), &Calculadora);
        }

        gtk_grid_attach(GTK_GRID(Cuadricula), Boton, Columna, Fila + 1, 1, 1);
    }
}

gtk_widget_show_all(Ventana);
gtk_main();

return 0;
}
