// The demo's buttons, texts and colours. The pages are in scr_lc_pages, the self-test in scr_lc_tests.

#macro DEMO_W 1280
#macro DEMO_H 720
#macro DEMO_AUTOTEST false // the Android and iOS scripts turn it on: there are no environment variables
#macro Autotest:DEMO_AUTOTEST true // the configuration Autotest does too
#macro DEMO_BACK #12161f
#macro DEMO_PANEL #1b2230
#macro DEMO_LINE #2d3850
#macro DEMO_TEXT #e8eef8
#macro DEMO_SOFT #8b9ab5
#macro DEMO_HOT #ffb454
#macro DEMO_COOL #5cc8ff
#macro DEMO_GOOD #7bdc9a
#macro DEMO_BAD #ff7a7a
#macro DEMO_LILAC #c39bff

/// @param {Real} _size height of the letters' line in pixels
function demo_text(_x, _y, _text, _color = DEMO_TEXT, _size = 24, _align = fa_left)
{
    draw_set_font(fnt_lc);
    draw_set_halign(_align);
    var _s = _size / 32;
    draw_text_transformed_color(_x, _y, _text, _s, _s, 0, _color, _color, _color, _color, 1);
    draw_set_halign(fa_left);
}
function demo_round(_x, _y, _w, _h, _color, _r = 12)
{
    draw_roundrect_color_ext(_x, _y, _x + _w - 1, _y + _h - 1, _r, _r, _color, _color, false);
}
function demo_dot(_x, _y, _r, _color) { draw_circle_color(_x, _y, _r, _color, _color, false); }
function demo_mouse_x() { return device_mouse_x_to_gui(0); }
function demo_mouse_y() { return device_mouse_y_to_gui(0); }
function demo_mouse_in(_x, _y, _w, _h)
{
    return point_in_rectangle(demo_mouse_x(), demo_mouse_y(), _x, _y, _x + _w, _y + _h);
}
/// Is the pointer on a button or panel of the page (not on the playing field)?
function demo_over_ui() { return demo_mouse_y() < 64 || obj_lc_app.ui_hit; }
/// A button: true when it was clicked or touched just now
function demo_button(_x, _y, _w, _h, _text, _lit = false, _size = 24)
{
    var _over = demo_mouse_in(_x, _y, _w, _h);
    if (_over) obj_lc_app.ui_next = true;
    demo_round(_x, _y, _w, _h, _lit ? #2c6e93 : (_over ? #35435f : #27324a));
    draw_set_font(fnt_lc);
    var _fit = min(_size, (_w - 10) * 32 / max(1, string_width(_text))); // a long label gets smaller letters
    demo_text(_x + _w / 2, _y + _h / 2 - _fit * 0.68, _text, _lit ? c_white : DEMO_TEXT, _fit, fa_center);
    return demo_press(_over);
}
/// Was a button pressed just now? In the autotest's button round, every button of a page is pressed once, one in each frame
function demo_press(_over)
{
    with (obj_lc_app)
    {
        if (!autotest) return _over && mouse_check_button_pressed(mb_left);
        var _k = press_seen;
        press_seen++;
        return _k == press_index;
    }
    return false;
}
/// A row of choices: returns the index chosen
function demo_choice(_x, _y, _w, _names, _value, _size = 20)
{
    var _n = array_length(_names), _bw = (_w - 6 * (_n - 1)) / _n;
    for (var _i = 0; _i < _n; _i++) if (demo_button(_x + _i * (_bw + 6), _y, _bw, 40, _names[_i], _i == _value, _size)) _value = _i;
    return _value;
}
/// A panel at the side of a page: the pointer on it is not on the field
function demo_panel(_x, _y, _w, _h)
{
    if (demo_mouse_in(_x, _y, _w, _h)) obj_lc_app.ui_next = true;
    draw_set_alpha(0.92);
    demo_round(_x, _y, _w, _h, DEMO_PANEL, 18);
    draw_set_alpha(1);
}
