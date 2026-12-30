#pragma once
#include <QElapsedTimer>
#include <QEvent>
#include <QPoint>

namespace CppProject
{
	struct AppWindow;

	// Traduz toques para o mouse que o código GML já entende
	struct TouchInput
	{
		bool handle(AppWindow* win, QEvent* event); // eventos do Qt
		void tick(AppWindow* win);                  // 1x por quadro

	private:
		enum State { Idle, Pending, Drag, Long, Two, Pan, Zoom, Tap, Lift };
		State state = Idle;
		int fingers = 0, frames = 0;
		QPoint start, pos, center, startCenter;
		qreal dist = 0, baseDist = 0;
		QElapsedTimer timer;
		void release(AppWindow* win);
	};
}
