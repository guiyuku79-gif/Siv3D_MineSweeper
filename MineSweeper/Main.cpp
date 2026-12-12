# include <Siv3D.hpp> // Siv3D v0.6.16
#include <queue>

enum class CellState {
	Covered,
	Open,
	Flagged,
};

constexpr int32 Columns = 9;
constexpr int32 Rows = 9;
constexpr int32 MineCount = 10;

struct Cell {
	CellState state = CellState::Covered;
	bool hasMine = false;
	int32 adjacentMines = 0;
};

using Board = Cell[Rows][Columns];

void CountAdjacentMines(Board& board)
{
	for (int32 row = 0; row < Rows; ++row)
	{
		for (int32 column = 0; column < Columns; ++column)
		{
			int32 count = 0;

			for (int32 dy = -1; dy <= 1; ++dy)
			{
				for (int32 dx = -1; dx <= 1; ++dx)
				{
					const int32 y = row + dy;
					const int32 x = column + dx;

					if (dx == 0 && dy == 0)
					{
						continue;
					}

					if (y < 0 || y >= Rows || x < 0 || x >= Columns)
					{
						continue;
					}

					if (board[y][x].hasMine)
					{
						++count;
					}
				}
			}

			board[row][column].adjacentMines = count;
		}
	}
}

void PlaceMines(Board& board, const Point firstCell) {
	Array<Point> candidates;

	for (int32 row = 0; row < Rows; ++row) {
		for (int32 column = 0; column < Columns; ++column) {
			const Point position{ column,row };

			if (position != firstCell) {
				candidates.push_back(position);
			}
		}
	}

	const int32 lastIndex = static_cast<int32>(candidates.size()) - 1;

	for (int32 i = 0; i < MineCount; ++i) {
		const int32 selected = Random(i, lastIndex);
		std::swap(candidates[i], candidates[selected]);

		const Point position = candidates[i];
		board[position.y][position.x].hasMine = true;
	}
}

void RevealCell(Board& board, const Point start)
{
	Cell& first = board[start.y][start.x];

	if (first.state != CellState::Covered)
	{
		return;
	}

	first.state = CellState::Open;

	if (first.hasMine || first.adjacentMines > 0)
	{
		return;
	}

	std::queue<Point> pending;
	pending.push(start);

	while (!pending.empty())
	{
		const Point current = pending.front();
		pending.pop();

		for (int32 dy = -1; dy <= 1; ++dy)
		{
			for (int32 dx = -1; dx <= 1; ++dx)
			{
				if (dx == 0 && dy == 0)
				{
					continue;
				}

				const int32 x = current.x + dx;
				const int32 y = current.y + dy;

				if (x < 0 || x >= Columns || y < 0 || y >= Rows)
				{
					continue;
				}

				Cell& neighbor = board[y][x];

				if (neighbor.state != CellState::Covered || neighbor.hasMine)
				{
					continue;
				}

				neighbor.state = CellState::Open;

				if (neighbor.adjacentMines == 0)
				{
					pending.push(Point{ x, y });
				}
			}
		}
	}
}
void Main()
{

	constexpr int32 CellSize = 40;
	constexpr int32 CellGap = 2;
	constexpr Point BoardOrigin{ 24,24 };

	Board board{};
	bool minesPlaced = false;

	const Font cellFont{ 20 };

	Window::Resize(408, 408);
	Scene::SetBackground(ColorF{ 0.12,0.15,0.20 });

	while (System::Update())
	{
		for (int32 row = 0; row < Rows; ++row) {
			for (int32 column = 0; column < Columns; ++column) {
				const int32 x = BoardOrigin.x + column * CellSize;
				const int32 y = BoardOrigin.y + row * CellSize;
				const Rect cell{ x,y,CellSize - CellGap,CellSize - CellGap };

				Cell& tile = board[row][column];
				CellState& state = tile.state;

				const bool hovered = cell.mouseOver();

				if (hovered && MouseL.down() && state == CellState::Covered)
				{
					if (!minesPlaced)
					{
						PlaceMines(board, Point{ column, row });
						CountAdjacentMines(board);
						minesPlaced = true;
					}

					RevealCell(board, Point{ column,row });
				}
				else if (hovered && MouseR.down() && state != CellState::Open) {
					state = (state == CellState::Flagged)
						? CellState::Covered
						: CellState::Flagged;
				}

				if (state == CellState::Open) {
					cell.draw(ColorF{ 0.74,0.78,0.84 });

					if (tile.hasMine) {
						cellFont(U"*").drawAt(cell.center(), ColorF{ 0.75,0.15,0.15 });
					}
					else if (tile.adjacentMines > 0) {
						cellFont(Format(tile.adjacentMines)).drawAt(
							cell.center(), ColorF{ 0.12, 0.15, 0.20 });
					}
				}
				else {
					cell.draw(hovered
						? ColorF{ 0.42,0.68,0.88 }
						: ColorF{ 0.25,0.33,0.43 });
					if (state == CellState::Flagged) {
						cellFont(U"F").drawAt(cell.center(), ColorF{ 1.0,0.80,0.30 });
					}
				}

				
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
