#include <iostream>
#include <list>
#include <deque>
#include <algorithm>
#include <random>
#include <string>
#include <stdexcept>

using namespace std;


class Card
{
public:
    enum Suit { HEARTS, DIAMONDS, CLUBS, SPADES };
    int value;   
    Suit suit;

    Card(int v, Suit s) : value(v), suit(s) {}

    friend ostream& operator<<(ostream& os, const Card& c)
    {
        const char* val = (c.value <= 10) ? nullptr : nullptr;
        string vstr;
        if (c.value >= 6 && c.value <= 10) vstr = char('0' + c.value);
        else if (c.value == 11) vstr = "J";
        else if (c.value == 12) vstr = "Q";
        else if (c.value == 13) vstr = "K";
        else                    vstr = "A";

        const char* sym = nullptr;
        switch (c.suit)
        {
        case HEARTS:   sym = "\u2665"; break;
        case DIAMONDS: sym = "\u2666"; break;
        case CLUBS:    sym = "\u2663"; break;
        case SPADES:   sym = "\u2660"; break;
        }
        return os << vstr << sym;
    }
};


class BustException : public runtime_error
{
public:
    BustException() : runtime_error("Перебор!") {}
};


class Hand
{
    list<Card> cards_;
public:
    void add(const Card& c) { cards_.push_back(c); }
    void clear() { cards_.clear(); }
    bool empty() const { return cards_.empty(); }
    size_t size() const { return cards_.size(); }

    int score() const
    {
        int sum = 0, aces = 0;
        for (const Card& c : cards_)
        {
            if (c.value >= 11 && c.value <= 13) sum += 10;
            else if (c.value == 14) { sum += 11; ++aces; }
            else                                sum += c.value;
        }
        while (sum > 21 && aces--) sum -= 10;
        return sum;
    }

    void show(bool hideSecond = false) const
    {
        size_t idx = 0;
        for (auto it = cards_.begin(); it != cards_.end(); ++it, ++idx)
        {
            if (hideSecond && idx == 1) { cout << "? "; continue; }
            cout << *it << ' ';
        }
        if (!hideSecond) cout << '(' << score() << ')';
        cout << '\n';
    }

    const Card& first() const { return cards_.front(); }   
};


class Deck
{
    deque<Card> deck_;
    mt19937 rng_{ random_device{}() };
public:
    Deck()
    {
        for (int d = 0; d < 4; ++d)
            for (int s = 0; s < 4; ++s)
                for (int v = 6; v <= 14; ++v)
                    deck_.emplace_back(v, static_cast<Card::Suit>(s));
        shuffle(deck_.begin(), deck_.end(), rng_);
    }

    Card draw()
    {
        Card c = deck_.front();
        deck_.pop_front();
        return c;
    }
};


class Player
{
protected:
    Hand hand_;
public:
    virtual ~Player() = default;

    void take(const Card& c) { hand_.add(c); }
    void clearHand() { hand_.clear(); }
    int  score() const { return hand_.score(); }
    void showHand() const { hand_.show(); }
    void showFirstOnly() const { hand_.show(true); }
    bool blackjack() const { return hand_.size() == 2 && score() == 21; }
    void checkBust() const { if (score() > 21) throw BustException(); }
};

class Dealer : public Player
{
public:
    void play(Deck& d)
    {
        while (score() < 17) take(d.draw());
    }
};


class Game
{
    Deck deck;
    Player player;
    Dealer dealer;
public:
    void run()
    {
        try
        {
            player.clearHand();
            dealer.clearHand();

            // раздача
            player.take(deck.draw());
            player.take(deck.draw());
            dealer.take(deck.draw());
            dealer.take(deck.draw());

            cout << "Ваши карты: ";
            player.showHand();

            cout << "Карта дилера: ";
            dealer.showFirstOnly();

            if (player.blackjack())
            {
                cout << "БЛЭК-ДЖЕК! Победа!\n";
                return;
            }

            char cmd;
            while (true)
            {
                cout << "Взять карту? (y/n): ";
                cin >> cmd;
                if (cmd != 'y') break;
                player.take(deck.draw());
                player.showHand();
                player.checkBust();
            }

            dealer.play(deck);

            cout << "\nКарты дилера: ";
            dealer.showHand();

            if (dealer.score() > 21) cout << "Дилер перебрал. Вы выиграли!\n";
            else if (player.score() > dealer.score()) cout << "Вы выиграли по очкам!\n";
            else if (player.score() < dealer.score()) cout << "Вы проиграли по очкам.\n";
            else cout << "Ровно.\n";
        }
        catch (const BustException&)
        {
            cout << "Перебор! Вы проиграли.\n";
        }
    }
};


int main()
{
    setlocale(LC_ALL, "");
    Game g;
    g.run();
    return 0;
}
