# include <Siv3D.hpp> // Siv3D v0.6.16

void Main()
{
	constexpr int32 Columns = 9;
	constexpr int32 Rows = 9;
	constexpr int32 CellSize = 40;
	constexpr int32 CellGap = 2;
	constexpr Point BoardOrigin{ 24,24 };

	Window::Resize(408, 408);
	Scene::SetBackground(ColorF{ 0.12,0.15,0.20 });

	while (System::Update())
	{
		for (int32 row = 0; row < Rows; ++row) {
			for (int32 column = 0; column < Columns; ++column) {
				const int32 x = BoardOrigin.x + column * CellSize;
				const int32 y = BoardOrigin.y + row * CellSize;
				const Rect cell{ x,y,CellSize - CellGap,CellSize - CellGap };

				const ColorF color = cell.mouseOver()
					? ColorF{0.42,0.68,0.88}
					: ColorF{ 0.25,0.33,0.43 };

					cell.draw(color);
			}
		}
	}
}

//
// - Debug ビルド: プログラムの最適化を減らす代わりに、エラーやクラッシュ時に詳細な情報を得られます。
//
// - Release ビルド: 最大限の最適化でビルドします。
//
// - [デバッグ] メニュー → [デバッグの開始] でプログラムを実行すると、[出力] ウィンドウに詳細なログが表示され、エラーの原因を探せます。
//
// - Visual Studio を更新した直後は、プログラムのリビルド（[ビルド]メニュー → [ソリューションのリビルド]）が必要な場合があります。
//
