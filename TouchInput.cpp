#include "TouchInput.hpp"
#include "AppHandler.hpp"
#include "AppWindow.hpp"
#include "Generated/GmlFunc.hpp"
#include <QGuiApplication>
#include <QLineF>
#include <QScreen>
#include <QTouchEvent>

namespace CppProject
{
	bool TouchInput::handle(AppWindow* win, QEvent* event)
	{
		QEvent::Type t = event->type();
		if (t != QEvent::TouchBegin && t != QEvent::TouchUpdate &&
			t != QEvent::TouchEnd && t != QEvent::TouchCancel)
			return false;

		const auto points = static_cast<QTouchEvent*>(event)->touchPoints();
		fingers = 0;
		if (t == QEvent::TouchBegin || t == QEvent::TouchUpdate)
			for (const auto& p : points)
				if (p.state() != Qt::TouchPointReleased)
					fingers++;

		if (!points.isEmpty())
			pos = points[0].pos().toPoint();
		if (points.size() >= 2)
		{
			center = ((points[0].pos() + points[1].pos()) / 2).toPoint();
			dist = QLineF(points[0].pos(), points[1].pos()).length();
		}

		if (t == QEvent::TouchBegin)
		{
			release(win);
			state = Pending;
			frames = 0;
			start = pos;
			timer.start();
			App->mouseWindow = win;
			win->mousePos = win->mouseLastPos = pos; // evita salto da câmera
		}
		if (t == QEvent::TouchCancel)
		{
			release(win);
			state = Idle;
		}
		if (fingers >= 2 && (state == Pending || state == Drag || state == Long))
		{
			release(win);
			state = Two;
			startCenter = center;
			baseDist = dist;
		}
		event->accept();
		return true;
	}

	void TouchInput::release(AppWindow* win)
	{
		win->mouseDown[mb_left] = false;
		win->mouseDown[mb_right] = false;
		win->mouseUnlock = true;
		App->keyStateMap[vk_shift].down = false;
	}

	void TouchInput::tick(AppWindow* win)
	{
		const qreal slop = QGuiApplication::primaryScreen()->physicalDotsPerInch() * 0.12;
		frames++;

		switch (state)
		{
			case Pending:
				if (fingers == 0) // toque: aperta agora, solta no próximo quadro
				{
					win->mouseDown[mb_left] = true;
					state = Tap;
				}
				else if (QLineF(start, pos).length() > slop)
				{
					win->mousePos = start; // o GML precisa ver o clique na origem
					win->mouseDown[mb_left] = true;
					state = Drag;
				}
				else if (timer.elapsed() > 450)
				{
					win->mouseDown[mb_right] = true;
					state = Long;
				}
				break;

			case Drag:
			case Long:
				win->mousePos = pos;
				if (fingers == 0) { release(win); state = Idle; }
				break;

			case Two:
				if (fingers < 2) { state = Lift; break; }
				if (qAbs(dist - baseDist) > slop * 2)
					state = Zoom;
				else if (QLineF(startCenter, center).length() > slop)
				{
					win->mousePos = win->mouseLastPos = startCenter;
					App->keyStateMap[vk_shift].down = true;
					state = Pan;
					frames = 0;
				}
				break;

			case Zoom:
				if (fingers < 2) { state = Lift; break; }
				win->mousePos = center;
				if (dist > baseDist * 1.15) { win->mouseWheel = -1; baseDist = dist; }      // aproxima
				else if (dist < baseDist / 1.15) { win->mouseWheel = 1; baseDist = dist; } // afasta
				break;

			case Pan:
				if (fingers < 2) { release(win); state = Lift; break; }
				win->mouseDown[mb_left] = true;
				if (frames > 1) win->mousePos = center;
				break;

			case Tap:
				release(win);
				state = Idle;
				break;

			case Lift: // ignora o dedo que sobrou
				if (fingers == 0) state = Idle;
				break;

			default:
				break;
		}
	}
}
