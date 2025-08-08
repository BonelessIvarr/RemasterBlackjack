#include <iostream>
#include <array>
#include <cassert>

class Card {
public:
	enum CardRank {
		RANK_TWO,
		RANK_TREE,
		RANK_FOUR,
		RANK_FIVE,
		RANK_SIX,
		RANK_SEVEN,
		RANK_EIGHT,
		RANK_NINE,
		RANK_TEN,
		RANK_JACK,
		RANK_QUEEN,
		RANK_KING,
		RANK_ACE,
		RANK_SIZE
	};

	enum CardSuit {
		SUIT_CLUBS,
		SUIT_DIAMONDS,
		SUIT_HEARTS,
		SUIT_SPADES,
		SUIT_SIZE
	};
private:
	CardRank m_rank;
	CardSuit m_suit;

public:
	Card(CardRank rank = RANK_SIZE, CardSuit suit = SUIT_SIZE) : m_rank(rank), m_suit(suit) {}

	void printCard() const {
		switch (m_rank)
		{
		case RANK_TWO:   std::cout << "2"; break;
		case RANK_TREE:  std::cout << "3"; break;
		case RANK_FOUR:  std::cout << "4"; break;
		case RANK_FIVE:  std::cout << "5"; break;
		case RANK_SIX:   std::cout << "6"; break;
		case RANK_SEVEN: std::cout << "7"; break;
		case RANK_EIGHT: std::cout << "8"; break;
		case RANK_NINE:  std::cout << "9"; break;
		case RANK_TEN:   std::cout << "10"; break;
		case RANK_JACK:  std::cout << "J"; break;
		case RANK_QUEEN: std::cout << "Q"; break;
		case RANK_KING:  std::cout << "K"; break;
		case RANK_ACE:   std::cout << "A"; break;
		};

		switch (m_suit) {
		case SUIT_CLUBS:    std::cout << "C"; break;
		case SUIT_DIAMONDS: std::cout << "D"; break;
		case SUIT_HEARTS:   std::cout << "H"; break;
		case SUIT_SPADES:   std::cout << "S"; break;
		};
	}
	int getCardValue() const {
		switch (m_rank)
		{
		case RANK_TWO:   return 2;
		case RANK_TREE:  return 3;
		case RANK_FOUR:  return 4;
		case RANK_FIVE:  return 5;
		case RANK_SIX:   return 6;
		case RANK_SEVEN: return 7;
		case RANK_EIGHT: return 8;
		case RANK_NINE:  return 9;
		case RANK_TEN:   return 10;
		case RANK_JACK:  return 10;
		case RANK_QUEEN: return 10;
		case RANK_KING:  return 10;
		case RANK_ACE:   return 11;
		}
	};
};


class Deck {
private:
	std::array<Card, 52> m_deck;
	int m_cardIndex = 0;
	int getRandomNumber(int min, int max)
	{
		static const double fraction = 1.0 / (static_cast<double>(RAND_MAX) + 1.0);
		return static_cast<int>(rand() * fraction * (max - min + 1) + min);
	}

	void swapCard(Card& a, Card& b) {
		Card temp = a;
		a = b;
		b = temp;
	}

public:
	Deck() {
		int card = 0;
		for (int suit = 0; suit < Card::SUIT_SIZE; ++suit)
			for (int rank = 0; rank < Card::RANK_SIZE; ++rank)
			{
				m_deck[card] = Card(static_cast<Card::CardRank>(rank), static_cast<Card::CardSuit>(suit));
				++card;
			}
	}

	void printDeck() const {
		for (const auto& card : m_deck)
		{
			card.printCard();
			std::cout << " ";
		}
		std::cout << "\n";
	};

	void shuffleDeck() {
		for (int i = 0; i < 52; ++i) {
			int swapIndex = getRandomNumber(0, 51);
			swapCard(m_deck[i], m_deck[swapIndex]);
		}
	}

	const Card& dealCard() {
		assert(m_cardIndex < 52);
		return m_deck[m_cardIndex++];
	}
};

char getPlayerChoise() {
	std::cout << "press (h) to hit, or (s) to stand: ";
	char choise;
	do {
		std::cin >> choise;

	} while (choise != 'h' && choise != 's');

	return choise;
}

bool playBlackjack(Deck &deck) {

	int dealerTotal = 0;
	int playerTotal = 0;

	dealerTotal += deck.dealCard().getCardValue();
	std::cout << "The dealer is showing: " << dealerTotal << "\n";

	playerTotal += deck.dealCard().getCardValue();
	playerTotal += deck.dealCard().getCardValue();

	while (1) {
		std::cout << "You have: " << playerTotal << std::endl;

		if (playerTotal > 21) {
			return false;
		}

		char choise = getPlayerChoise();
		if (choise == 's') {
			break;
		}

		playerTotal += deck.dealCard().getCardValue();
	}

	while (dealerTotal < 17) {
		dealerTotal += deck.dealCard().getCardValue();
		std::cout << "The dealer now has: " << dealerTotal << "\n";
	}

	if (dealerTotal > 21) {
		return true;
	}

	return(playerTotal > dealerTotal);
}

int main()
{
	srand(static_cast<unsigned int>(time(0)));
	rand();

	Deck deck;
	deck.shuffleDeck();

	if (playBlackjack(deck)) {
		std::cout << "You win!";
	}
	else {
		std::cout << "You lose!";
	}
	return 0;
}