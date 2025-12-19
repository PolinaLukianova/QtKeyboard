#include "keyboard.hpp"
#include <QKeyEvent>

using biv::KeyBoard;

KeyBoard::KeyBoard(const int width, QTextEdit* display_ref, QWidget* parent) 
	: button_width(width / 29), display(display_ref), QWidget(parent) {

	keyboard_data = new KeyBoardData();
	
    QGridLayout* keys_layout = new QGridLayout(this);
	keys_layout->setContentsMargins(0, 0, 0, 0);
    keys_layout->setSpacing(5);
	
	// 1-я линия
	create_buttons(keyboard_data->get_line1(), keys_layout, 0, 0);
	
	KeyBoardButton* backspace_btn = new KeyBoardButton("Удалить");
	backspace_btn->setMinimumSize(2 * button_width, button_width);
	connect(backspace_btn, &QPushButton::clicked, this, &KeyBoard::on_backspace_clicked);
	keys_layout->addWidget(backspace_btn, 0, 26, 2, 3);
	buttons[8] = backspace_btn;

	// 2-я линия
	KeyBoardButton* tab_btn = new KeyBoardButton("Tab");
	tab_btn->setMinimumSize(2 * button_width, button_width);
	connect(tab_btn, &QPushButton::clicked, this, &KeyBoard::on_tab_clicked);
	keys_layout->addWidget(tab_btn, 2, 0, 2, 3);
	buttons[9] = tab_btn;
	
	create_buttons(keyboard_data->get_line2(), keys_layout, 2, 3);
	
	// 3-я линия
	KeyBoardButton* caps_btn = new KeyBoardButton("Caps");
	caps_btn->setMinimumSize(2 * button_width, button_width);
	caps_btn->setCheckable(true);
	connect(caps_btn, &QPushButton::clicked, this, &KeyBoard::on_caps_clicked);
	keys_layout->addWidget(caps_btn, 4, 0, 2, 4);
	
	create_buttons(keyboard_data->get_line3(), keys_layout, 4, 4);
	
	KeyBoardButton* enter_btn = new KeyBoardButton("Enter");
	enter_btn->setMinimumSize(2 * button_width, button_width);
	connect(enter_btn, &QPushButton::clicked, this, &KeyBoard::on_enter_clicked);
	keys_layout->addWidget(enter_btn, 4, 26, 2, 3);
	buttons[13] = enter_btn;
	
	// 4-я линия
	KeyBoardButton* left_shift_btn = new KeyBoardButton("Shift");
	left_shift_btn->setMinimumSize(2 * button_width, button_width);
	left_shift_btn->setCheckable(true);
	connect(left_shift_btn, &QPushButton::clicked, this, &KeyBoard::on_shift_clicked);
	keys_layout->addWidget(left_shift_btn, 6, 0, 2, 5);
	
	create_buttons(keyboard_data->get_line4(), keys_layout, 6, 5);
	
	KeyBoardButton* right_shift_btn = new KeyBoardButton("Shift");
	right_shift_btn->setMinimumSize(2 * button_width, button_width);
	right_shift_btn->setCheckable(true);
	connect(right_shift_btn, &QPushButton::clicked, this, &KeyBoard::on_shift_clicked);
	keys_layout->addWidget(right_shift_btn, 6, 25, 2, 4);

	// 5-я линия
	KeyBoardButton* space = new KeyBoardButton();
	space->setMinimumSize(8 * button_width, button_width);
	connect(space, &QPushButton::clicked, this, &KeyBoard::on_space_clicked);
	keys_layout->addWidget(space, 8, 7, 2, 16);
	buttons[32] = space;
}

void KeyBoard::animate_button(const int code) {
	if (buttons.find(code) != buttons.end()) {
		buttons.at(code)->animateClick();
	}
}

QString KeyBoard::get_key_text(const int code) const {
	const std::vector<KeyData>& keys = KeyBoardData::get_all_keys();
	
	for (const auto& key_data : keys) {
		if (key_data.code == code) {
			bool uppercase = caps_lock ^ shift_pressed;
			if (uppercase) {
				return key_data.text;
			} else {
				return key_data.text.toLower();
			}
		}
	}
	
	return "";
}

bool KeyBoard::is_key_allowed(const int code) const noexcept {
	return keyboard_data->is_key_allowed(code);
}

void KeyBoard::set_caps_lock(bool state) {
	caps_lock = state;
	update_keyboard_layout();
}

void KeyBoard::set_shift_pressed(bool state) {
	shift_pressed = state;
	update_keyboard_layout();
}

void KeyBoard::update_keyboard_layout() {
	const std::vector<KeyData>& keys = KeyBoardData::get_all_keys();
	
	for (auto& pair : buttons) {
		int code = pair.first;
		KeyBoardButton* btn = pair.second;
		
		if (code == 8 || code == 32 || code == 9 || code == 13) continue;
		
		for (const auto& key_data : keys) {
			if (key_data.code == code) {
				bool uppercase = caps_lock ^ shift_pressed;
				if (uppercase) {
					btn->setText(key_data.text);
				} else {
					btn->setText(key_data.text.toLower());
				}
				break;
			}
		}
	}
}

void KeyBoard::on_button_clicked() {
	KeyBoardButton* button = qobject_cast<KeyBoardButton*>(sender());
	if (button && display) {
		QString text_to_add = button->text();
		display->insertPlainText(text_to_add);
		
		if (shift_pressed) {
			shift_pressed = false;
			update_keyboard_layout();
		}
	}
}

void KeyBoard::on_backspace_clicked() {
	if (display) {
		QTextCursor cursor = display->textCursor();
		if (cursor.hasSelection()) {
			cursor.removeSelectedText();
		} else {
			cursor.deletePreviousChar();
		}
	}
}

void KeyBoard::on_space_clicked() {
	if (display) {
		display->insertPlainText(" ");
	}
}

void KeyBoard::on_tab_clicked() {
	if (display) {
		display->insertPlainText("\t");
	}
}

void KeyBoard::on_caps_clicked() {
	caps_lock = !caps_lock;
	update_keyboard_layout();
}

void KeyBoard::on_shift_clicked() {
	shift_pressed = !shift_pressed;
	update_keyboard_layout();
}

void KeyBoard::on_enter_clicked() {
	if (display) {
		display->insertPlainText("\n");
	}
}

// ----------------------------------------------------------------------------
// 									PRIVATE
// ----------------------------------------------------------------------------
void KeyBoard::create_buttons(
	const std::vector<KeyData>& data, 
	QGridLayout* layout, 
	const int line,
	const int start_position
) {
	for (int i = 0; i < data.size(); i++) {
        KeyBoardButton* btn = new KeyBoardButton(data[i].text);
		btn->setMinimumSize(button_width, button_width);
        
		connect(btn, &QPushButton::clicked, this, &KeyBoard::on_button_clicked);
		
		layout->addWidget(btn, line, i * 2 + start_position, 2, 2);
		
		buttons[data[i].code] = btn;
	}
}
