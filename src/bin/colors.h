#ifndef RAGE_COLORS_H
#define RAGE_COLORS_H
// RAGE-DYNCOLORS: colores del tema de Elementary activo aplicados a los layouts de Rage.
#include <Elementary.h>

typedef struct { const char *src; const char *dst; } Rage_Color_Map;

// clase del tema de Elementary -> clases propias de Rage que debe seguir (ademas de la clase en si)
static const Rage_Color_Map _rage_color_map[] = {
   { ":bg", "/bg/normal/background" },
   { ":selected", "/bg/selected" },
};
#define RAGE_COLOR_N ((int)(sizeof(_rage_color_map) / sizeof(_rage_color_map[0])))

typedef struct { Eina_Bool ok; int c[12]; } Rage_Color_Val;
static Rage_Color_Val _rage_color_val[RAGE_COLOR_N];
static Eina_Bool _rage_color_loaded = EINA_FALSE;

static void
_rage_colors_load(Evas_Object *any)
{
   Eina_Stringshare *path;
   Evas_Object *p;
   int i;

   _rage_color_loaded = EINA_TRUE;
   path = elm_theme_group_path_find(NULL, "elm/win/base/default");
   if (!path) return;
   p = edje_object_add(evas_object_evas_get(any));
   if (p)
     {
        if (edje_object_file_set(p, path, "elm/win/base/default"))
          {
             for (i = 0; i < RAGE_COLOR_N; i++)
               {
                  int *c = _rage_color_val[i].c;
                  _rage_color_val[i].ok = edje_object_color_class_get
                    (p, _rage_color_map[i].src,
                     &c[0], &c[1], &c[2], &c[3], &c[4], &c[5],
                     &c[6], &c[7], &c[8], &c[9], &c[10], &c[11]);
               }
          }
        evas_object_del(p);
     }
   eina_stringshare_del(path);
}

static inline void
rage_colors_apply(Evas_Object *lay)
{
   Evas_Object *ed;
   int i;

   if (!lay) return;
   if (!_rage_color_loaded) _rage_colors_load(lay);
   ed = elm_layout_edje_get(lay);
   if (!ed) return;
   for (i = 0; i < RAGE_COLOR_N; i++)
     {
        int *c = _rage_color_val[i].c;
        if (!_rage_color_val[i].ok) continue;
        edje_object_color_class_set(ed, _rage_color_map[i].src,
                                    c[0], c[1], c[2], c[3], c[4], c[5],
                                    c[6], c[7], c[8], c[9], c[10], c[11]);
        edje_object_color_class_set(ed, _rage_color_map[i].dst,
                                    c[0], c[1], c[2], c[3], c[4], c[5],
                                    c[6], c[7], c[8], c[9], c[10], c[11]);
     }
}
#endif
