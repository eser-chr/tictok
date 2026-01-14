#include <memory>
#include <iostream>
#include <array>
#include <vector>
#include <cstdint>
#include <cassert>
#include <map>
#include <unordered_set>

struct Pos
{
    int row;
    int col;

    bool operator==(Pos const &other) const
    {
        return row == other.row && col == other.col;
    }
};

namespace std
{
    template <>
    struct hash<Pos>
    {
        size_t operator()(Pos const &p) const
        {
            return hash<int>()(p.row) ^ (hash<int>()(p.col) << 1);
        }
    };
}

enum class Symbol : uint8_t
{
    x = 1,
    o = 2,
    underscore = 3 // Changed '_' to 'underscore' for a valid identifier};
};

struct Cell
{
    Symbol state{Symbol::underscore};
};

class Board
{
public:
    using board_t = std::vector<std::vector<Cell>>;
    Board(size_t ROWS, size_t COLS) : m_ROWS(ROWS), m_COLS(COLS)
    {
        m_board.resize(ROWS);
        for (auto &row : m_board)
        {
            row.resize(COLS);
        }
    }

    Symbol check_subboard(Pos const &center)
    {
        auto [row, col] = center;

        assert(row > 0 && row < static_cast<int>(m_ROWS) - 1);
        assert(col > 0 && col < static_cast<int>(m_COLS) - 1);

        std::map<Symbol, size_t> counter = {{Symbol::o, 0}, {Symbol::x, 0}, {Symbol::underscore, 0}};

        // Row check
        for (int row_counter = row - 1; row_counter <= row + 1; row_counter++)
        {
            counter[Symbol::o] = 0;
            counter[Symbol::x] = 0;
            counter[Symbol::underscore] = 0;
            for (int col_counter = col - 1; col_counter<= col+1; col_counter++)
            {
                counter[m_board[row_counter][col_counter].state]++;
            }

            if (counter[Symbol::o] == 3)
                return Symbol::o;
            if (counter[Symbol::x] == 3)
                return Symbol::x;
        }

        // Col check
        for (int col_counter = col - 1; col_counter<=col+1; col_counter++)
        {
            counter[Symbol::o] = 0;
            counter[Symbol::x] = 0;
            counter[Symbol::underscore] = 0;
            for (int row_counter = row - 1; row_counter <= row + 1; row_counter++)
            {
                counter[m_board[row_counter][col_counter].state]++;
            }
            if (counter[Symbol::o] == 3)
                return Symbol::o;
            if (counter[Symbol::x] == 3)
                return Symbol::x;
        }

        // Diagonal check
        std::array<int, 2> factors = {-1, 1}; // Counts for the 2 diagonals
        for (auto factor : factors)
        {
            counter[Symbol::o] = 0;
            counter[Symbol::x] = 0;
            counter[Symbol::underscore] = 0;

            for (int offset = -1; offset != 1; offset++)
            {
                counter[m_board[row + offset][col + (factor * offset)].state]++;
            }
            if (counter[Symbol::o] == 3)
                return Symbol::o;
            if (counter[Symbol::x] == 3)
                return Symbol::x;
        }

        return Symbol::underscore;
    }

    Symbol check_winner(Pos center)
    {
        auto centers = _get_centers(center);
        for (auto const &center : centers)
        {
            auto subborad_winner = check_subboard(center);
            if (check_subboard(center) == Symbol::underscore)
                continue;
            return subborad_winner;
        }
        return Symbol::underscore;
    }

private:
    std::unordered_set<Pos> _get_centers(Pos const &center)
    {
        auto [row, col] = center;
        std::array<Pos, 6> tmp;
        size_t index = 0;
        std::array<int, 2> factors = {-1, 1}; // Counts for the 2 diagonals
        for (auto factor : factors)
        {
            for (int offset = -1; offset != 1; offset++)
            {
                tmp[index] = Pos{row + offset, col + (factor * offset)};
                index++;
            }
        }

        return {tmp.begin(), tmp.end()};
    }

    void _correct_center_for_boundaries(Pos &center)
    {
        auto [row, col] = center;
        if (row < 1)
            row = 1;
        if (col < 1)
            col = 1;
        if (row > static_cast<int>(m_ROWS) - 2)
            row = static_cast<int>(m_ROWS) - 2;
        if (col > static_cast<int>(m_COLS) - 2)
            col = static_cast<int>(m_COLS) - 2;
    }

    size_t m_ROWS{};
    size_t m_COLS{};
    board_t m_board{};
};

enum class PlayerType
{
    HUMAN,
    MACHINE
};

class GUI;
class Player
{

public:
    Player(std::string const &name, Symbol const &symbol, size_t score, PlayerType const &playertype) : m_name(name),  m_symbol(symbol), m_score(score), m_playertype(playertype) {}
    virtual Pos play(Board const &board, GUI const &gui) = 0;
    virtual ~Player() = default;

    std::string_view get_name() const
    {
        return m_name;
    }

private:
    std::string m_name;
    Symbol m_symbol;
    size_t m_score;
    PlayerType m_playertype;
};

class GUI
{
public:
    virtual ~GUI() = default;
    virtual Pos human_player_play(Player const &player, Board const &board) const = 0;
    virtual void display(Board const &board) const = 0;
    virtual void display_winner(Player const &player, Board const &board) const = 0;
    // virtual void winner(Board const&board) const = 0;
};

class CLIGUI : public GUI
{
public:
    Pos human_player_play(Player const &player, Board const &board) const override
    { // To be implemented
        return {0, 0};
    }
    void display(Board const &board) const
    {
        std::cout << "I am dispalying the board. Logic needs to be implemnted \n";
    }
    void display_winner(Player const &player, Board const &board) const
    {
        std::cout << "Player :" << player.get_name() << " is winner. Logic needs to be implemnted \n";
    }
};

class HumanPlayer : public Player
{

public:
    HumanPlayer(std::string const &name, Symbol const &symbol, size_t score, PlayerType const &playertype) 
    : Player(name, symbol, score, playertype) {}
    Pos play(Board const &board, GUI const &gui) override
    {
        return gui.human_player_play(*this, board);
    }
};

class Game
{
public:
    Game(std::string const &name_x, std::string const &name_o) : m_board(3, 3), m_gui_ptr(std::make_unique<CLIGUI>())
    {
        m_players[0] = std::make_unique<HumanPlayer>(name_x, Symbol::x, 0, PlayerType::HUMAN);
        m_players[1] = std::make_unique<HumanPlayer>(name_o, Symbol::o, 0, PlayerType::HUMAN);
    }

    void main()
    {
        std::cout << "Start playing" << std::endl;
    }

private:
    Board m_board;
    std::unique_ptr<GUI> m_gui_ptr;
    std::array<std::unique_ptr<Player>, 2> m_players;
};

int main()
{
    Game game{"Chris", "John"};
    game.main();
}