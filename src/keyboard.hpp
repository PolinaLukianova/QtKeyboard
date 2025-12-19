#pragma once

#include <cstddef>
#include <unordered_map>

#include <QGridLayout>
#include <QTextEdit>
#include <QWidget>

#include "keyboard_button.hpp"
#include "keyboard_data.hpp"
#include "key_data.hpp"

namespace biv {
	class KeyBoard : public QWidget {
		Q_OBJECT
		
		private:
			const int button_width;
			std::unordered_map<int, KeyBoardButton*> buttons;
			
			KeyBoardData* keyboard_data;
			QTextEdit* display;
			
			bool caps_lock = false;
			bool shift_pressed = false;
		
		public:
			KeyBoard(const int width, QTextEdit* display_ref, QWidget* parent = nullptr);
			
			void animate_button(const int code);
			QString get_key_text(const int code) const;
			bool is_key_allowed(const int code) const noexcept;
			
			void set_caps_lock(bool state);
			void set_shift_pressed(bool state);
			void update_keyboard_layout();
			
		private slots:
			void on_button_clicked();
			void on_backspace_clicked();
			void on_space_clicked();
			void on_tab_clicked();
			void on_caps_clicked();
			void on_shift_clicked();
			void on_enter_clicked();
			
		private:
			void create_buttons(
				const std::vector<KeyData>& data, 
				QGridLayout* layout, 
				const int line,
				const int start_position
			);
	};
}
