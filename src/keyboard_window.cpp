#include "keyboard_window.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QVBoxLayout>
#include <QDebug>

using biv::KeyBoardWindow;

KeyBoardWindow::KeyBoardWindow(QWidget* parent) : QWidget(parent) {
	const int keyboard_width = 1160;
	resize(keyboard_width, 710);
    setWindowTitle("Клавиатура");
	
	QPixmap pixmap;
	QStringList possiblePaths = {
		"img/radostnii-smail.png",
		"C:/Projects/QtKeyboard/img/radostnii-smail.png",
		"../img/radostnii-smail.png",
		"radostnii-smail.png"
	};
	
	for (const QString& path : possiblePaths) {
		pixmap.load(path);
		if (!pixmap.isNull()) {
			break;
		}
	}
	
	QLabel* image = new QLabel(this);
	image->setFixedSize(200, 200);
	image->setPixmap(pixmap);
	image->setScaledContents(true);
	
	QHBoxLayout* smail_layout = new QHBoxLayout();
	smail_layout->addWidget(image);

    display = new QTextEdit();
	display->setMinimumHeight(80);
	display->setFont(QFont("Roboto", 20));
    display->setReadOnly(false);
	display->setText("");
	display->setFocus();

	keyboard = new KeyBoard(keyboard_width, display);

    QVBoxLayout* main_layout = new QVBoxLayout(this);
	main_layout->addLayout(smail_layout);
    main_layout->addWidget(display);
    main_layout->addWidget(keyboard);
	
	setFocusPolicy(Qt::StrongFocus);
}

void KeyBoardWindow::keyPressEvent(QKeyEvent* event) {
	const int key = event->nativeVirtualKey();
	
	if (event->key() == Qt::Key_CapsLock) {
		static bool capsState = false;
		capsState = !capsState;
		keyboard->set_caps_lock(capsState);
		keyboard->animate_button(key);
		event->accept();
		return;
	}
	
	if (event->key() == Qt::Key_Shift || 
		event->key() == Qt::Key_Shift + 1) {
		keyboard->set_shift_pressed(true);
		event->accept();
		return;
	}
	
	// Backspace
	if (key == 8) {
		keyboard->animate_button(8);
		event->accept();
		return;
	}
	
	// Enter
	if (key == 13) { 
		keyboard->animate_button(13);
		event->accept();
		return;
	}
	
	// Space
	if (key == 32) {
		keyboard->animate_button(32);
		event->accept();
		return;
	}
	
	// Tab
	if (key == 9) {
		keyboard->animate_button(9);
		event->accept();
		return;
	}
	
	if (keyboard->is_key_allowed(key)) {
		keyboard->animate_button(key);
		event->accept();
		return;
	}
	
	QWidget::keyPressEvent(event);
}

void KeyBoardWindow::keyReleaseEvent(QKeyEvent* event) {
	if (event->key() == Qt::Key_Shift || 
		event->key() == Qt::Key_Shift + 1) {
		keyboard->set_shift_pressed(false);
	}
	
	QWidget::keyReleaseEvent(event);
}