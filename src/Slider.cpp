/*
 * Copyright (c) 2026 ThorVG project. All rights reserved.

 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:

 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.

 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include "Example.h"

/************************************************************************/
/* Slider                                                               */
/*                                                                      */
/* A minimal interactive slider: a thin track with a blue progress      */
/* fill and a white pill thumb that casts a soft shadow. Drag the       */
/* thumb or click anywhere on the track to change the value.            */
/************************************************************************/

//Layout
#define CANVAS_W  800
#define CANVAS_H  400
#define TRACK_W   640.0f
#define TRACK_X   ((CANVAS_W - TRACK_W) * 0.5f)
#define TRACK_CY  (CANVAS_H * 0.5f)
#define TRACK_H    20.0f

#define THUMB_W   130.0f
#define THUMB_H    84.0f


struct UserExample : tvgexam::Example
{
    tvg::Shape* blue = nullptr;    //filled part of the track
    tvg::Scene* thumb = nullptr;   //white pill + soft shadow
    float value = 0.4f;            //0.0 ~ 1.0
    bool dragging = false;

    //The shared track shape: the groove and the blue fill differ only in width.
    void track(tvg::Shape* shape, float width)
    {
        shape->appendRect(TRACK_X, TRACK_CY - TRACK_H * 0.5f, width, TRACK_H, TRACK_H * 0.5f, TRACK_H * 0.5f);
    }

    bool content(tvg::Canvas* canvas, uint32_t w, uint32_t h) override
    {
        //background
        auto bg = tvg::Shape::gen();
        bg->appendRect(0, 0, w, h);
        bg->fill(248, 248, 248);
        canvas->add(bg);

        //the empty groove
        auto groove = tvg::Shape::gen();
        track(groove, TRACK_W);
        groove->fill(214, 214, 218);
        canvas->add(groove);

        //the blue progress fill (rebuilt by apply(); the gradient is retained)
        blue = tvg::Shape::gen();
        auto grad = tvg::LinearGradient::gen();
        grad->linear(TRACK_X, 0, TRACK_X + TRACK_W, 0);
        tvg::Fill::ColorStop stops[2];
        stops[0] = {0.0f, 96, 150, 245, 255};
        stops[1] = {1.0f, 56, 108, 240, 255};
        grad->colorStops(stops, 2);
        blue->fill(grad);
        canvas->add(blue);

        //the thumb: a white pill with a soft drop shadow, slid via translate
        thumb = tvg::Scene::gen();

        auto pill = tvg::Shape::gen();
        pill->appendRect(TRACK_X - THUMB_W * 0.5f, TRACK_CY - THUMB_H * 0.5f, THUMB_W, THUMB_H, THUMB_H * 0.5f, THUMB_H * 0.5f);
        pill->fill(255, 255, 255);
        thumb->add(pill);

        thumb->add(tvg::SceneEffect::DropShadow, 0, 30, 63, 26, 90.0, 1.5, 6.0, 50);   //rgba, angle, dist, sigma, quality
        canvas->add(thumb);

        apply();
        return true;
    }

    //Reposition the blue fill and the thumb for the current `value`.
    void apply()
    {
        auto dx = value * TRACK_W;

        blue->reset();   //keeps the gradient fill
        track(blue, dx);

        thumb->translate(dx, 0);
    }

    //Map a mouse x onto the track. Returns false if (x, y) is off the slider.
    bool grab(int32_t x, int32_t y)
    {
        if (y < (int)(TRACK_CY - THUMB_H) || y > (int)(TRACK_CY + THUMB_H)) return false;   //generous vertical slop
        if (x < (int)(TRACK_X - THUMB_W * 0.5f) || x > (int)(TRACK_X + TRACK_W + THUMB_W * 0.5f)) return false;

        auto v = ((float)x - TRACK_X) / TRACK_W;
        value = (v < 0.0f) ? 0.0f : (v > 1.0f ? 1.0f : v);
        return true;
    }

    bool clickdown(tvg::Canvas* canvas, int32_t x, int32_t y) override
    {
        if (!grab(x, y)) return false;
        dragging = true;
        apply();
        canvas->update();
        return true;
    }

    bool motion(tvg::Canvas* canvas, int32_t x, int32_t y) override
    {
        if (!dragging) return false;
        auto prev = value;
        grab(x, (int32_t)TRACK_CY);       //track horizontally even if the cursor drifts
        if (value == prev) return false;  //ignore no-op moves
        apply();
        canvas->update();
        return true;
    }

    bool clickup(tvg::Canvas* canvas, int32_t x, int32_t y) override
    {
        dragging = false;
        return false;
    }
};


/************************************************************************/
/* Entry Point                                                          */
/************************************************************************/

int main(int argc, char **argv)
{
    return tvgexam::main(new UserExample, argc, argv, false, CANVAS_W, CANVAS_H);
}
