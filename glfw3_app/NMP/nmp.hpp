#pragma once
//=========================================================================//
/*! @file
	@brief  NECRONOMICON PINBALL glfw3_app メイン・クラス
	@author 平松邦仁 (hira@rvf-rc45.net)
	@copyright	Copyright (C) 2026 Kunihito Hiramatsu @n
				Released under the MIT license @n
				https://github.com/hirakuni45/glfw3_app/blob/master/LICENSE
*/
//=========================================================================//
#include <format>
#include "main.hpp"
#include "utils/i_scene.hpp"
#include "utils/director.hpp"
#include "widgets/widget.hpp"
#include "widgets/widget_frame.hpp"
#include "widgets/widget_terminal.hpp"
#include "widgets/widget_filer.hpp"
#include "widgets/widget_dialog.hpp"
#include "widgets/widget_spinbox.hpp"
#include "widgets/widget_button.hpp"
#include "widgets/widget_slider.hpp"
#include "gl_fw/gltexfb.hpp"
#include "snd_io/pcm.hpp"
#include "utils/fifo.hpp"
#include "utils/format.hpp"
#include "utils/input.hpp"

#include "src/saturn.h"
#include "nmp_core.hpp"

static constexpr uint32_t mobj_pad_max_ = 1024;
static uint32_t mobj_idx_pos_ = 0;
static uint32_t mobj_idx_last_ = 0;
static MOBJ mobj_pad_[mobj_pad_max_];

extern "C" {

	void start_motion_object(void)
	{
		mobj_idx_pos_ = 0;
		mobj_idx_last_ = 0;
	}

	void setup_motion_object(const void* mobj)
	{
		if(mobj_idx_pos_ < mobj_pad_max_) {
			auto p = static_cast<const MOBJ*>(mobj);
			mobj_pad_[mobj_idx_pos_] = *p;
			mobj_idx_pos_++;
		} else {
			std::cout << "Too match MOBJ..." << std::endl;
		}
	}

	void end_motion_object(void)
	{
		mobj_idx_last_ = mobj_idx_pos_;
	}
}

namespace app {

	//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
	/*!
		@brief	NMP シーン・クラス
	*/
	//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
	class nmp : public utils::i_scene {

		utils::director<core>&	director_;

		gui::widget_frame*		terminal_frame_;
		gui::widget_terminal*	terminal_core_;
		bool					terminal_;

		gui::widget_filer*		filer_;

		gui::widget_frame*		menu_frame_;
		bool					menu_;
		gui::widget_spinbox*	state_slot_;
		gui::widget_button*		state_save_;
		gui::widget_button*		state_load_;
		gui::widget_button*		nes_reset_;
		gui::widget_slider*		volume_;

		gui::widget_dialog*		dialog_;

		gl::texfb				texfb_;

		static const int fb_width_   = 640;
		static const int fb_height_  = 448;
		static const int sample_rate_ = 44100;
		static const int audio_len_   = sample_rate_ / 60;
		static constexpr uint16_t EMU_TYPE_MASK = 3;
		static constexpr uint16_t EMU_TYPE_MOBJ = 0;
		static constexpr uint16_t EMU_TYPE_RESIZE = 1;
		static constexpr uint16_t EMU_TYPE_LINE = 2;
		static constexpr uint16_t EMU_TYPE_MESH = 3;

		uint8_t		fb_[fb_width_ * fb_height_ * 4];

		uint32_t pad_() noexcept
		{
			gl::core& core = gl::core::get_instance();
			const auto& dev = core.get_device();

			uint32_t keybits = 0;
			// A
			if(dev.get_level(gl::device::key::COMMA)) {
				keybits |= SATURN_PAD_A;
			}
			if(dev.get_level(gl::device::key::GAME_0)) {
				keybits |= SATURN_PAD_A;
			}
			// B
			if(dev.get_level(gl::device::key::PERIOD)) {
				keybits |= SATURN_PAD_B;
			}
			if(dev.get_level(gl::device::key::GAME_1)) {
				keybits |= SATURN_PAD_B;
			}
			// C
			if(dev.get_level(gl::device::key::SLASH)) {
				keybits |= SATURN_PAD_C;
			}
			if(dev.get_level(gl::device::key::GAME_2)) {
				keybits |= SATURN_PAD_C;
			}

			if(dev.get_level(gl::device::key::LEFT_SHIFT)) {
				keybits |= SATURN_PAD_LEFT;
			}
			if(dev.get_level(gl::device::key::GAME_4)) {
				keybits |= SATURN_PAD_LEFT;
			}
			if(dev.get_level(gl::device::key::RIGHT_SHIFT)) {
				keybits |= SATURN_PAD_RIGHT;
			}
			if(dev.get_level(gl::device::key::GAME_5)) {
				keybits |= SATURN_PAD_RIGHT;
			}

			if(dev.get_level(gl::device::key::UP)) {
				keybits |= SATURN_DIR_UP;
			}
			if(dev.get_level(gl::device::key::W)) {
				keybits |= SATURN_DIR_UP;
			}
			if(dev.get_level(gl::device::key::GAME_UP)) {
				keybits |= SATURN_DIR_UP;
			}
			if(dev.get_level(gl::device::key::DOWN)) {
				keybits |= SATURN_DIR_DOWN;
			}
			if(dev.get_level(gl::device::key::Z)) {
				keybits |= SATURN_DIR_DOWN;
			}
			if(dev.get_level(gl::device::key::GAME_DOWN)) {
				keybits |= SATURN_DIR_DOWN;
			}
			if(dev.get_level(gl::device::key::RIGHT)) {
				keybits |= SATURN_DIR_RIGHT;
			}
			if(dev.get_level(gl::device::key::S)) {
				keybits |= SATURN_DIR_RIGHT;
			}
			if(dev.get_level(gl::device::key::GAME_RIGHT)) {
				keybits |= SATURN_DIR_RIGHT;
			}
			if(dev.get_level(gl::device::key::LEFT)) {
				keybits |= SATURN_DIR_LEFT;
			}
			if(dev.get_level(gl::device::key::A)) {
				keybits |= SATURN_DIR_LEFT;
			}
			if(dev.get_level(gl::device::key::GAME_LEFT)) {
				keybits |= SATURN_DIR_LEFT;
			}

			if(dev.get_level(gl::device::key::ENTER)) {
				keybits |= SATURN_PAD_START;
			}
			if(dev.get_level(gl::device::key::GAME_3)) {
				keybits |= SATURN_PAD_START;
			}

			if(dev.get_level(gl::device::key::ESCAPE)) {
//				keybits |= KEY_BITS_ESC;
			}
			if(dev.get_level(gl::device::key::TAB)) {
//				keybits |= SATURN_PAD_;
			}
			return keybits;
		}

		void service_SATURN_BG() noexcept
		{
			int xp, yp;
			get_BG_POSITION(&xp, &yp);

			const uint8_t* org = get_VDP2_VRAM_TOP();  // 8 bits color 1024x512
			uint8_t* dst = fb_;
			for(int y = 0; y < fb_height_; ++y) {
				const uint8_t *src = &org[((y + yp) & 511) * 1024];
				const uint32_t* clut = GetCLUT();
				for(int x = 0; x < fb_width_; ++x) {
					uint8_t idx = src[(x + xp) & 1023];
					*dst++ = (clut[idx]) & 0xff;
					*dst++ = (clut[idx] >> 8) & 0xff;
					*dst++ = (clut[idx] >> 16) & 0xff;
					*dst++ = 255;
				}
			}
		}

		void render_line(const MOBJ& mobj) noexcept
		{
			int xp = 0;
			int yp = 0;
			get_BG_POSITION(&xp, &yp);

			int yt = mobj.y;
			int xt = mobj.x;
//			int ye = mobj.v;
			int xe = mobj.h;
			if(yt < 0) yt = 0;
			else if(yt >= 448) return;
			if(xt < 0) xt = 0;
			else if(xt >= 640) return;
			if(xe < 0) return;
			else if(xe > 640) xe = 640;
			const uint8_t* src = get_VDP2_VRAM_TOP();

			src += (yt + yp) * 1024 + (xt + xp);
			uint8_t *dst = &fb_[(yt * fb_width_ + xt) * 4];
			const uint32_t* clut_org = GetCLUT();
			for(int x = xt; x < xe; ++x) {
				uint8_t idx = *src++;
				uint32_t c = clut_org[idx];
				dst[0] = c & 0xff;
				dst[1] = (c >> 8) & 0xff;
				dst[2] = (c >> 16) & 0xff;
				dst[3] = 255;
				dst += 4;
			}
		}

		// alpha 50%
		void render_mesh(const MOBJ& mobj) noexcept
		{
			int xp = 0;
			int yp = 0;
			get_BG_POSITION(&xp, &yp);

			int yt = mobj.y;
			int xt = mobj.x;
//			int ye = mobj.v;
			int xe = mobj.h;
			if(yt < 0) yt = 0;
			else if(yt >= 448) return;
			if(xt < 0) xt = 0;
			else if(xt >= 640) return;
			if(xe < 0) return;
			else if(xe > 640) xe = 640;
			const uint8_t* src = get_VDP2_VRAM_TOP();

			src += (yt + yp) * 1024 + (xt + xp);
			uint8_t *dst = &fb_[(yt * fb_width_ + xt) * 4];
			const uint32_t* clut_org = GetCLUT();
			for(int x = xt; x < xe; ++x) {
				uint8_t r = dst[0] >> 1;
				uint8_t g = dst[1] >> 1;
				uint8_t b = dst[2] >> 1;
				uint8_t idx = *src++;
				uint32_t c = clut_org[idx];
				dst[0] = ((c & 0xff) >> 1) + r;
				dst[1] = (((c >> 8) & 0xff) >> 1) + g;
				dst[2] = (((c >> 16) & 0xff) >> 1) + b;
				dst[3] = 255;
				dst += 4;
			}
		}

		void render_mobj(const MOBJ& mobj) noexcept
		{
			static constexpr uint16_t VDP1_CMD_H_FLIP = 0x0010;
			static constexpr uint16_t VDP1_CMD_V_FLIP = 0x0020;
			static constexpr uint16_t EMU_CLIP_Y440	  = 0x0100;

			uint32_t sy = mobj.chasiz & 0xff;  // 元の高さ(resize)
			uint32_t sx = mobj.cx;  // 元の横幅(resize)
			int yt = mobj.y;
			int xt = mobj.x;
			int ye = mobj.y + mobj.v;
			int xe = mobj.x + mobj.h;
			uint32_t dy;
			uint32_t dx;
			uint8_t type = mobj.flip & EMU_TYPE_MASK;
			if(type == EMU_TYPE_RESIZE) {
				if(mobj.v == 0 || mobj.h == 0) {
					return;
				}
				dy = (sy << 8) / mobj.v;
				dx = (sx << 8) / mobj.h;
				if((sx << 8) <= dx || (sy << 8) <= dy) {
					return;
				}
			} else if(type == EMU_TYPE_MOBJ) {
				dy = 0x100;
				dx = 0x100;
			} else if(type == EMU_TYPE_LINE) {
				render_line(mobj);
				return;
			} else if(type == EMU_TYPE_MESH) {
				render_mesh(mobj);
				return;
			}

			const uint32_t* clut_org = GetCLUT();
			clut_org += mobj.color;

			const uint8_t* src = get_VDP1_VRAM_TOP();
			src += static_cast<uint32_t>(mobj.chaptr) << 3;

			bool h_flip = false;
			if((mobj.flip & VDP1_CMD_H_FLIP) != 0) {
				h_flip = true;
			}
			bool v_flip = false;
			if((mobj.flip & VDP1_CMD_V_FLIP) != 0) {
				v_flip = true;
			}
			bool clip440y = false;
			if((mobj.flip & EMU_CLIP_Y440) != 0) {
				clip440y = true;
			}

			if(mobj.mode == 0) {
				dx >>= 1;
			}

			uint32_t dyy = 0;
			for(int y = yt; y < ye; ++y) {
				uint32_t dxx = (dyy >> 8) * sx;
				dyy += dy;
				if(mobj.mode == 0) {  // 16 color
					dxx <<= 7;
				} else {  // 256 color
					dxx <<= 8;
				}
				if(y >= 0 && y < fb_height_) {
					if(clip440y && y >= 440) continue;
				} else {
					continue;
				}
				uint8_t* dst;
				if(v_flip) {
					dst = &fb_[(ye - y + yt - 1) * fb_width_ * 4];
				} else {
					dst = &fb_[y * fb_width_ * 4];
				}
				for(int x = xt; x < xe; ++x) {
					if(x >= 0 && x < fb_width_) {
						uint8_t idx = src[dxx >> 8];
						if(mobj.mode == 0) {  // 16 color
							if((dxx & 0x80) == 0) idx >>= 4;
							else idx &= 0xf;
						}
						uint32_t c = clut_org[idx];
						if(idx != 0) {
							uint32_t l;
							if(h_flip) {
								l = (xe - x + xt - 1) * 4;
							} else {
								l = x * 4;
							}
							dst[l + 0] = c & 0xff;
							dst[l + 1] = (c >> 8) & 0xff;
							dst[l + 2] = (c >> 16) & 0xff;
							dst[l + 3] = 255;
						}
					}
					dxx += dx;
				}
			}
		}

		void service_SATURN_OBJ() noexcept
		{
			for(uint32_t i = 0; i < mobj_idx_last_; ++i) {
				render_mobj(mobj_pad_[i]);
			}
		}

	public:
		//-----------------------------------------------------------------//
		/*!
			@brief  コンストラクター
		*/
		//-----------------------------------------------------------------//
		nmp(utils::director<core>& d) noexcept : director_(d),
			terminal_frame_(nullptr), terminal_core_(nullptr), terminal_(false),
			menu_frame_(nullptr), menu_(false),
			volume_(nullptr),
			dialog_(nullptr),
			texfb_()
		{ }


		//-----------------------------------------------------------------//
		/*!
			@brief  デストラクター
		*/
		//-----------------------------------------------------------------//
		virtual ~nmp() { }


		//-----------------------------------------------------------------//
		/*!
			@brief  初期化
		*/
		//-----------------------------------------------------------------//
		void initialize() noexcept
		{
			gl::core& core = gl::core::get_instance();

			using namespace gui;
			widget_director& wd = director_.at().widget_director_;
			{  	// ターミナル
				{
					widget::param wp(vtx::irect(10, 10, 200, 200));
					widget_frame::param wp_;
					wp_.plate_param_.set_caption(15);
					terminal_frame_ = wd.add_widget<widget_frame>(wp, wp_);
					terminal_frame_->enable(terminal_);
				}
				{
					widget::param wp(vtx::irect(0), terminal_frame_);
					widget_terminal::param wp_;
					wp_.enter_func_ = [=] (const std::u32string& inp) {
						auto s = utils::utf32_to_utf8(inp);
///						tools_.command(s);
					};
					terminal_core_ = wd.add_widget<widget_terminal>(wp, wp_);

///					emu::tools::set_terminal(terminal_core_);
				}
			}

			{  	// ファイラー
				widget::param wp(vtx::irect(10, 10, 200, 200));
				widget_filer::param wp_(core.get_current_path(), "");
				wp_.select_file_func_ = [=](const std::string& fn) {

///					if(nes_insertcart(fn.c_str()) == 0) {
///						nes_file_ = fn;
///						nes_play_ = true;
///						tools_.enable();
///					} else {
///						nes_file_ = "";
///						nes_play_ = false;
///						dialog_->enable();
///						dialog_->set_text("NES file false:\n'" + fn + "'");
///						tools_.enable(false);
///					}

				};
				filer_ = wd.add_widget<widget_filer>(wp, wp_);
				filer_->enable(false);
			}

			{
				{   // メニュー
					widget::param wp(vtx::irect(20, 20, 210, 200));
					widget_frame::param wp_;
					wp_.plate_param_.set_caption(15);
					menu_frame_ = wd.add_widget<widget_frame>(wp, wp_);
					menu_frame_->enable(false);
					menu_frame_->at_param().state_.set(widget::state::SIZE_LOCK);
				}
				{   // スピン・ボックス
					widget::param wp(vtx::irect(10, 35, 90, 30), menu_frame_);
					widget_spinbox::param wp_(0, 0, 9);
					wp_.select_func_ = [=] (widget_spinbox::state st, int before, int newpos) {
						return std::format("{}", newpos);
					};
					state_slot_ = wd.add_widget<widget_spinbox>(wp, wp_);
				}
				{ // ステート・セーブ
					widget::param wp(vtx::irect(110, 35+40*0, 90, 30), menu_frame_);
					widget_button::param wp_("Save");
					state_save_ = wd.add_widget<widget_button>(wp, wp_);
					state_save_->at_local_param().select_func_ = [=](int id) {
///						state_setslot(get_state_no_());
///						if(state_save() != 0) {
///							dialog_->set_text("Save state error");
///							dialog_->enable();
///						} else {
///							if(filer_ != nullptr) filer_->rescan_center();
///						}
					};

				}
				{ // ステート・ロード
					widget::param wp(vtx::irect(110, 35+40*1, 90, 30), menu_frame_);
					widget_button::param wp_("Load");
					state_load_ = wd.add_widget<widget_button>(wp, wp_);
					state_load_->at_local_param().select_func_ = [=](int id) {
///						state_setslot(get_state_no_());
///						if(!nes_play_) {
///							dialog_->set_text("Load state error: 'NES file not load'");
///							dialog_->enable();
///						} else if(state_load() != 0) {
///							dialog_->set_text("Load state error");
///							dialog_->enable();
///						}
					};
				}
				{ // リセット
					widget::param wp(vtx::irect(10, 35+40*2, 90, 30), menu_frame_);
					widget_button::param wp_("Reset");
					nes_reset_ = wd.add_widget<widget_button>(wp, wp_);
					nes_reset_->at_local_param().select_func_ = [=](int id) {
///						nes_reset(HARD_RESET);
					};
				}
				{   // ボリューム
					widget::param wp(vtx::irect(10, 35+40*3, 190, 20), menu_frame_);
					widget_slider::param wp_(0.5f);
					volume_ = wd.add_widget<widget_slider>(wp, wp_);
				}
			}

			{   // Daialog
				widget::param wp(vtx::irect(70, 70, 300, 150));
				widget_dialog::param wp_;
				wp_.style_ = widget_dialog::style::OK;
				dialog_ = wd.add_widget<widget_dialog>(wp, wp_);
				dialog_->enable(false);
			}

			texfb_.initialize(fb_width_, fb_height_, 32);

			// プリファレンスの取得
			sys::preference& pre = director_.at().preference_;
			if(filer_ != nullptr) {
				filer_->load(pre);
			}
			if(terminal_frame_ != nullptr) {
				terminal_frame_->load(pre);
			}
			if(menu_frame_ != nullptr) {
				menu_frame_->load(pre, false, false);
			}
			if(volume_ != nullptr) {
				volume_->load(pre);
			}

			main_nmp(0);
		}


		//-----------------------------------------------------------------//
		/*!
			@brief  アップデート
		*/
		//-----------------------------------------------------------------//
		void update() noexcept
		{
			gl::core& core = gl::core::get_instance();
			const gl::device& dev = core.get_device();

			if(dev.get_negative(gl::device::key::F1)) {
				filer_->enable(!filer_->get_enable());
			}
			if(dev.get_negative(gl::device::key::F5)) {
				terminal_ = !terminal_;
				terminal_frame_->enable(terminal_);
			}
			if(dev.get_positive(gl::device::key::F2)) {
				menu_ = !menu_;
				menu_frame_->enable(menu_);
			}

			uint32_t keybits = pad_();

			EntryVsync(keybits);  // NMP API
			ExitVsync();   // NMP API
			ServiceTask();  // NMP API

			service_SATURN_BG();
			service_SATURN_OBJ();

			texfb_.rendering(gl::texfb::IMAGE::RGBA, (const char*)&fb_[0]);
			texfb_.flip();

			// ストリームのゲイン(volume)を設定
			if(volume_ != nullptr) {
				auto vol = volume_->get_slider_param().position_;
				al::sound& sound = director_.at().sound_;
				sound.set_gain_stream(vol);
			}

			gui::widget_director& wd = director_.at().widget_director_;
			wd.update();
		}


		//-----------------------------------------------------------------//
		/*!
			@brief  レンダリング
		*/
		//-----------------------------------------------------------------//
		void render() noexcept
		{
			gl::core& core = gl::core::get_instance();

			const vtx::spos& siz = core.get_rect().size;

			texfb_.setup_matrix(0, 0, siz.x, siz.y);

			float scale = 1.0f;
			float ofsx = 0.0f;
			float ofsy = 0.0f;
			if(siz.x < siz.y) {
				scale = static_cast<float>(siz.x) / static_cast<float>(fb_width_);
				float h = static_cast<float>(fb_height_);
				ofsy = (static_cast<float>(siz.y) - h * scale) * 0.5f;
			} else {
				scale = static_cast<float>(siz.y) / static_cast<float>(fb_height_);
				float w = static_cast<float>(fb_width_);
				ofsx = (static_cast<float>(siz.x) - w * scale) * 0.5f;
			}
			gl::glTranslate(ofsx, ofsy);
			gl::glScale(scale);
			texfb_.draw();

			director_.at().widget_director_.service();
			director_.at().widget_director_.render();
		}


		//-----------------------------------------------------------------//
		/*!
			@brief  廃棄
		*/
		//-----------------------------------------------------------------//
		void destroy() noexcept
		{
			sys::preference& pre = director_.at().preference_;
			if(filer_ != nullptr) {
				filer_->save(pre);
			}
			if(terminal_frame_ != nullptr) {
				terminal_frame_->save(pre);
			}
			if(menu_frame_ != nullptr) {
				menu_frame_->save(pre);
			}
			if(volume_ != nullptr) {
				volume_->save(pre);
			}
		}
	};
}