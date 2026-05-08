#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "matrix.h"

#define CELL_W 58
#define CELL_H 38

/* ════════════════════════════════════════════════════════════════════
   CSS — dark "terminal-inspired" theme
   ════════════════════════════════════════════════════════════════════ */
static const char CSS[] =
    /* Window background */
    "window { background-color: #0d1117; }"

    /* Header bar */
    ".header {"
    "  background-color: #161b22;"
    "  border-bottom: 2px solid #f0a500;"
    "  padding: 14px 20px;"
    "}"
    ".header-title {"
    "  color: #f0a500;"
    "  font-size: 22px;"
    "  font-weight: bold;"
    "  font-family: 'Courier New', monospace;"
    "  letter-spacing: 3px;"
    "}"
    ".header-sub {"
    "  color: #8b949e;"
    "  font-size: 12px;"
    "  font-family: monospace;"
    "}"

    /* Matrix input panels */
    ".panel {"
    "  background-color: #161b22;"
    "  border: 1px solid #30363d;"
    "  border-radius: 8px;"
    "  padding: 14px;"
    "  margin: 8px;"
    "}"
    ".panel-title {"
    "  color: #58a6ff;"
    "  font-size: 14px;"
    "  font-weight: bold;"
    "  font-family: monospace;"
    "}"
    ".dim-label {"
    "  color: #8b949e;"
    "  font-size: 12px;"
    "  font-family: monospace;"
    "}"
    "spinbutton {"
    "  background-color: #21262d;"
    "  color: #c9d1d9;"
    "  border: 1px solid #30363d;"
    "  border-radius: 4px;"
    "  font-family: monospace;"
    "}"
    "spinbutton text { color: #c9d1d9; }"

    /* Matrix entry cells */
    ".matrix-entry {"
    "  background-color: #0d1117;"
    "  color: #79c0ff;"
    "  border: 1px solid #1f6feb;"
    "  border-radius: 4px;"
    "  font-family: monospace;"
    "  font-size: 14px;"
    "  font-weight: bold;"
    "}"
    ".matrix-entry:focus {"
    "  border-color: #58a6ff;"
    "  background-color: #121d2f;"
    "}"
    "entry.matrix-entry text { color: #79c0ff; }"

    /* Generate button */
    ".gen-btn {"
    "  background-color: #21262d;"
    "  color: #58a6ff;"
    "  border: 1px solid #1f6feb;"
    "  border-radius: 6px;"
    "  font-family: monospace;"
    "  font-size: 12px;"
    "  padding: 4px 14px;"
    "}"
    ".gen-btn:hover { background-color: #1f6feb; color: #ffffff; }"

    /* Multiply button */
    ".multiply-btn {"
    "  background-color: #f0a500;"
    "  color: #0d1117;"
    "  border-radius: 8px;"
    "  font-size: 16px;"
    "  font-weight: bold;"
    "  font-family: monospace;"
    "  padding: 10px 44px;"
    "  border: none;"
    "}"
    ".multiply-btn:hover { background-color: #ffc107; }"
    ".multiply-btn:active { background-color: #d08800; }"

    /* Result panel */
    ".result-panel {"
    "  background-color: #161b22;"
    "  border: 1px solid #f0a500;"
    "  border-radius: 8px;"
    "  padding: 14px;"
    "  margin: 8px;"
    "}"
    ".result-title {"
    "  color: #f0a500;"
    "  font-size: 14px;"
    "  font-weight: bold;"
    "  font-family: monospace;"
    "}"
    ".result-cell {"
    "  background-color: #0c2415;"
    "  color: #3fb950;"
    "  border: 1px solid #2ea043;"
    "  border-radius: 4px;"
    "  font-family: monospace;"
    "  font-size: 14px;"
    "  font-weight: bold;"
    "  padding: 4px 8px;"
    "}"
    ".result-placeholder {"
    "  color: #30363d;"
    "  font-family: monospace;"
    "  font-size: 13px;"
    "}"

    /* Status bar */
    ".status-ok  { color: #3fb950; font-family: monospace; font-size: 12px; }"
    ".status-err { color: #f85149; font-family: monospace; font-size: 12px; }"
    ".status-box { background-color: #161b22; border-top: 1px solid #21262d; padding: 6px 16px; }";


/* ════════════════════════════════════════════════════════════════════
   Application State
   ════════════════════════════════════════════════════════════════════ */
typedef struct {
    /* Spin buttons for dimensions */
    GtkWidget *a_row_spin, *a_col_spin;
    GtkWidget *b_row_spin, *b_col_spin;

    /* Boxes that hold the dynamically-created entry grids */
    GtkWidget *a_entry_box;
    GtkWidget *b_entry_box;
    GtkWidget *result_box;

    /* Entry widgets for each cell */
    GtkWidget *a_entries[MAX_DIM][MAX_DIM];
    GtkWidget *b_entries[MAX_DIM][MAX_DIM];

    int a_rows, a_cols;
    int b_rows, b_cols;
    int a_generated, b_generated;

    GtkWidget *status_label;
} App;


/* ════════════════════════════════════════════════════════════════════
   Helpers
   ════════════════════════════════════════════════════════════════════ */
static void set_status(App *app, const char *msg, gboolean is_error)
{
    gtk_label_set_text(GTK_LABEL(app->status_label), msg);
    GtkStyleContext *ctx = gtk_widget_get_style_context(app->status_label);
    if (is_error) {
        gtk_style_context_remove_class(ctx, "status-ok");
        gtk_style_context_add_class(ctx, "status-err");
    } else {
        gtk_style_context_remove_class(ctx, "status-err");
        gtk_style_context_add_class(ctx, "status-ok");
    }
}

static void clear_container(GtkWidget *box)
{
    GList *children = gtk_container_get_children(GTK_CONTAINER(box));
    for (GList *l = children; l; l = l->next)
        gtk_widget_destroy(GTK_WIDGET(l->data));
    g_list_free(children);
}

/* Build a rows×cols grid of entry widgets and store them in entries[][] */
static GtkWidget *make_entry_grid(GtkWidget *entries[][MAX_DIM],
                                  int rows, int cols)
{
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 5);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 5);
    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            GtkWidget *e = gtk_entry_new();
            gtk_entry_set_text(GTK_ENTRY(e), "0");
            gtk_entry_set_alignment(GTK_ENTRY(e), 0.5);
            gtk_entry_set_width_chars(GTK_ENTRY(e), 4);
            gtk_widget_set_size_request(e, CELL_W, CELL_H);
            gtk_style_context_add_class(
                gtk_widget_get_style_context(e), "matrix-entry");
            entries[i][j] = e;
            gtk_grid_attach(GTK_GRID(grid), e, j, i, 1, 1);
        }
    }
    return grid;
}


/* ════════════════════════════════════════════════════════════════════
   Callbacks
   ════════════════════════════════════════════════════════════════════ */
static void on_generate_a(GtkButton *btn, gpointer data)
{
    (void)btn;
    App *app = (App *)data;
    app->a_rows = (int)gtk_spin_button_get_value(GTK_SPIN_BUTTON(app->a_row_spin));
    app->a_cols = (int)gtk_spin_button_get_value(GTK_SPIN_BUTTON(app->a_col_spin));

    clear_container(app->a_entry_box);
    GtkWidget *g = make_entry_grid(app->a_entries, app->a_rows, app->a_cols);
    gtk_box_pack_start(GTK_BOX(app->a_entry_box), g, FALSE, FALSE, 0);
    gtk_widget_show_all(app->a_entry_box);
    app->a_generated = 1;

    set_status(app, "  Matrix A ready — fill in values.", FALSE);
}

static void on_generate_b(GtkButton *btn, gpointer data)
{
    (void)btn;
    App *app = (App *)data;
    app->b_rows = (int)gtk_spin_button_get_value(GTK_SPIN_BUTTON(app->b_row_spin));
    app->b_cols = (int)gtk_spin_button_get_value(GTK_SPIN_BUTTON(app->b_col_spin));

    clear_container(app->b_entry_box);
    GtkWidget *g = make_entry_grid(app->b_entries, app->b_rows, app->b_cols);
    gtk_box_pack_start(GTK_BOX(app->b_entry_box), g, FALSE, FALSE, 0);
    gtk_widget_show_all(app->b_entry_box);
    app->b_generated = 1;

    set_status(app, "  Matrix B ready — fill in values.", FALSE);
}

static void on_multiply(GtkButton *btn, gpointer data)
{
    (void)btn;
    App *app = (App *)data;

    if (!app->a_generated || !app->b_generated) {
        set_status(app, "  Generate both matrices first!", TRUE);
        return;
    }
    if (app->a_cols != app->b_rows) {
        char msg[128];
        snprintf(msg, sizeof(msg),
                 "  Cannot multiply:  A columns (%d)  !=  B rows (%d)",
                 app->a_cols, app->b_rows);
        set_status(app, msg, TRUE);
        return;
    }

    /* Read values from entry widgets */
    Matrix a, b, result;
    a.rows = app->a_rows;  a.cols = app->a_cols;
    b.rows = app->b_rows;  b.cols = app->b_cols;

    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++)
            a.data[i][j] = atoi(gtk_entry_get_text(
                                    GTK_ENTRY(app->a_entries[i][j])));

    for (int i = 0; i < b.rows; i++)
        for (int j = 0; j < b.cols; j++)
            b.data[i][j] = atoi(gtk_entry_get_text(
                                    GTK_ENTRY(app->b_entries[i][j])));

    matrix_multiply(&a, &b, &result);

    /* Render result grid */
    clear_container(app->result_box);

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 5);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 5);
    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);

    for (int i = 0; i < result.rows; i++) {
        for (int j = 0; j < result.cols; j++) {
            char val[32];
            snprintf(val, sizeof(val), " %d ", result.data[i][j]);
            GtkWidget *lbl = gtk_label_new(val);
            gtk_widget_set_size_request(lbl, CELL_W, CELL_H);
            gtk_style_context_add_class(
                gtk_widget_get_style_context(lbl), "result-cell");
            gtk_grid_attach(GTK_GRID(grid), lbl, j, i, 1, 1);
        }
    }

    gtk_box_pack_start(GTK_BOX(app->result_box), grid, FALSE, FALSE, 0);
    gtk_widget_show_all(app->result_box);

    char msg[80];
    snprintf(msg, sizeof(msg),
             "  Done!  Result is a %d x %d matrix.",
             result.rows, result.cols);
    set_status(app, msg, FALSE);
}


/* ════════════════════════════════════════════════════════════════════
   Panel builder — reused for Matrix A and Matrix B
   ════════════════════════════════════════════════════════════════════ */
static GtkWidget *build_matrix_panel(const char *title_text,
                                     GtkWidget **row_spin_out,
                                     GtkWidget **col_spin_out,
                                     GtkWidget **entry_box_out,
                                     GCallback  gen_cb,
                                     App       *app)
{
    GtkWidget *panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_style_context_add_class(gtk_widget_get_style_context(panel), "panel");

    /* Title */
    GtkWidget *title = gtk_label_new(title_text);
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "panel-title");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(panel), title, FALSE, FALSE, 0);

    /* ── Dimension row ── */
    GtkWidget *dim_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);

    GtkWidget *rl = gtk_label_new("Rows:");
    gtk_style_context_add_class(gtk_widget_get_style_context(rl), "dim-label");

    GtkWidget *row_spin = gtk_spin_button_new_with_range(1, MAX_DIM, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(row_spin), 2);
    gtk_widget_set_size_request(row_spin, 56, -1);
    *row_spin_out = row_spin;

    GtkWidget *cl = gtk_label_new("Cols:");
    gtk_style_context_add_class(gtk_widget_get_style_context(cl), "dim-label");

    GtkWidget *col_spin = gtk_spin_button_new_with_range(1, MAX_DIM, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(col_spin), 2);
    gtk_widget_set_size_request(col_spin, 56, -1);
    *col_spin_out = col_spin;

    GtkWidget *gen_btn = gtk_button_new_with_label("Generate");
    gtk_style_context_add_class(gtk_widget_get_style_context(gen_btn), "gen-btn");
    g_signal_connect(gen_btn, "clicked", gen_cb, app);

    gtk_box_pack_start(GTK_BOX(dim_row), rl,       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(dim_row), row_spin, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(dim_row), cl,       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(dim_row), col_spin, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(dim_row), gen_btn,  FALSE, FALSE, 6);
    gtk_box_pack_start(GTK_BOX(panel), dim_row, FALSE, FALSE, 0);

    /* ── Entry area (filled dynamically on Generate) ── */
    GtkWidget *entry_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_halign(entry_box, GTK_ALIGN_CENTER);
    gtk_widget_set_size_request(entry_box, -1, 80);
    *entry_box_out = entry_box;
    gtk_box_pack_start(GTK_BOX(panel), entry_box, FALSE, FALSE, 4);

    return panel;
}


/* ════════════════════════════════════════════════════════════════════
   GTK activate — builds the full window
   ════════════════════════════════════════════════════════════════════ */
static void activate(GtkApplication *gapp, gpointer user_data)
{
    (void)user_data;

    App *app = g_new0(App, 1);

    /* ── Load CSS ── */
    GtkCssProvider *prov = gtk_css_provider_new();
    gtk_css_provider_load_from_data(prov, CSS, -1, NULL);
    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(prov),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(prov);

    /* ── Window ── */
    GtkWidget *window = gtk_application_window_new(gapp);
    gtk_window_set_title(GTK_WINDOW(window), "Matrix Multiplier");
    gtk_window_set_default_size(GTK_WINDOW(window), 920, 660);
    gtk_window_set_resizable(GTK_WINDOW(window), TRUE);

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(window), root);

    /* ── Header ── */
    GtkWidget *hdr_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_style_context_add_class(gtk_widget_get_style_context(hdr_box), "header");

    GtkWidget *hdr_title = gtk_label_new("[ MATRIX  MULTIPLIER ]");
    gtk_style_context_add_class(gtk_widget_get_style_context(hdr_title), "header-title");

    GtkWidget *hdr_sub = gtk_label_new(
        "Set dimensions  ->  Generate  ->  Enter values  ->  Multiply");
    gtk_style_context_add_class(gtk_widget_get_style_context(hdr_sub), "header-sub");

    gtk_box_pack_start(GTK_BOX(hdr_box), hdr_title, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hdr_box), hdr_sub,   FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), hdr_box, FALSE, FALSE, 0);

    /* ── Matrix panels (side-by-side) ── */
    GtkWidget *panels = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_box_set_homogeneous(GTK_BOX(panels), TRUE);

    GtkWidget *panel_a = build_matrix_panel(
        ">>  Matrix  A",
        &app->a_row_spin, &app->a_col_spin,
        &app->a_entry_box,
        G_CALLBACK(on_generate_a), app);

    GtkWidget *panel_b = build_matrix_panel(
        ">>  Matrix  B",
        &app->b_row_spin, &app->b_col_spin,
        &app->b_entry_box,
        G_CALLBACK(on_generate_b), app);

    gtk_box_pack_start(GTK_BOX(panels), panel_a, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(panels), panel_b, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(root), panels, FALSE, FALSE, 0);

    /* ── Multiply button ── */
    GtkWidget *btn_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_set_halign(btn_row, GTK_ALIGN_CENTER);
    gtk_widget_set_margin_top(btn_row, 12);
    gtk_widget_set_margin_bottom(btn_row, 12);

    GtkWidget *mult_btn = gtk_button_new_with_label("  x  MULTIPLY  ");
    gtk_style_context_add_class(gtk_widget_get_style_context(mult_btn), "multiply-btn");
    g_signal_connect(mult_btn, "clicked", G_CALLBACK(on_multiply), app);

    gtk_box_pack_start(GTK_BOX(btn_row), mult_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), btn_row, FALSE, FALSE, 0);

    /* ── Result panel ── */
    GtkWidget *res_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_style_context_add_class(gtk_widget_get_style_context(res_panel), "result-panel");
    gtk_widget_set_margin_start(res_panel, 8);
    gtk_widget_set_margin_end(res_panel, 8);
    gtk_widget_set_margin_bottom(res_panel, 8);

    GtkWidget *res_title = gtk_label_new(">>  Result  Matrix  C  =  A x B");
    gtk_style_context_add_class(gtk_widget_get_style_context(res_title), "result-title");
    gtk_widget_set_halign(res_title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(res_panel), res_title, FALSE, FALSE, 0);

    app->result_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_halign(app->result_box, GTK_ALIGN_CENTER);
    gtk_widget_set_size_request(app->result_box, -1, 64);

    /* Placeholder text */
    GtkWidget *placeholder = gtk_label_new("( result will appear here after multiply )");
    gtk_style_context_add_class(
        gtk_widget_get_style_context(placeholder), "result-placeholder");
    gtk_box_pack_start(GTK_BOX(app->result_box), placeholder, TRUE, TRUE, 0);

    gtk_box_pack_start(GTK_BOX(res_panel), app->result_box, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), res_panel, FALSE, FALSE, 0);

    /* ── Status bar ── */
    GtkWidget *status_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_style_context_add_class(gtk_widget_get_style_context(status_box), "status-box");
    gtk_widget_set_margin_start(status_box, 4);

    app->status_label = gtk_label_new("  Ready.");
    gtk_style_context_add_class(
        gtk_widget_get_style_context(app->status_label), "status-ok");
    gtk_widget_set_halign(app->status_label, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(status_box), app->status_label, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(root), status_box, FALSE, FALSE, 0);

    gtk_widget_show_all(window);
}


/* ════════════════════════════════════════════════════════════════════
   Entry point
   ════════════════════════════════════════════════════════════════════ */
int main(int argc, char **argv)
{
    GtkApplication *gapp =
        gtk_application_new("com.example.matrix_gui",
                            (GApplicationFlags)0);
    g_signal_connect(gapp, "activate", G_CALLBACK(activate), NULL);
    int ret = g_application_run(G_APPLICATION(gapp), argc, argv);
    g_object_unref(gapp);
    return ret;
}
