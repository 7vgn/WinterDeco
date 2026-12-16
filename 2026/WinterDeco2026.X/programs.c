/**
 * @file programs.c
 * @date 2026-12-11
 * @brief Implements programs.h
 */

#include<xc.h>
#include<stdio.h>
#include"led.h"
#include"programs.h"
#include"assert.h"

// Dummy functions that do nothing
void nullInit() {}
void nullUpdate(uint16_t clk, InputEvent events[NUM_SENSORS]) {}

// VERY simple (and terrible) PRNG
uint8_t random()
{
	static uint16_t seed;
	seed = (seed * 35 + 87);
	return (uint8_t)(seed >> 8);
}

//-----------------------------------------------------------------------------
// Program: Twinkle, twinkle

void twinkleInit()
{
	// Turn on all LEDs
	ledSetAll(0xff);
}

void twinkleUpdate(uint16_t clk, InputEvent events[NUM_SENSORS])
{
	// This program turns a random LED off for a brief moment.
	static uint8_t countdown = 0;
	if(countdown > 0)
	{
		countdown--;
		if(countdown == 0)
			// Countdown ended, turn all LEDs back on
			ledSetAll(0xff);
	}
	
	// Chance to turn a new LED off
	if(countdown == 0 && random() < 8)
	{
		// Choose a random LED
		uint8_t led = random() % 21;
		switch(led)
		{
			case 0:
				ledSet(LED_CENTER_11_GREEN, 0x00);
				ledSet(LED_CENTER_11_RED, 0x00);
				break;
			case 1:
				ledSet(LED_CENTER_12_GREEN, 0x00);
				ledSet(LED_CENTER_12_RED, 0x00);
				break;
			case 2:
				ledSet(LED_CENTER_13_GREEN, 0x00);
				ledSet(LED_CENTER_13_RED, 0x00);
				break;
			case 3:
				ledSet(LED_CENTER_21_GREEN, 0x00);
				ledSet(LED_CENTER_21_RED, 0x00);
				break;
			case 4:
				ledSet(LED_CENTER_22_GREEN, 0x00);
				ledSet(LED_CENTER_22_RED, 0x00);
				break;
			case 5:
				ledSet(LED_CENTER_23_GREEN, 0x00);
				ledSet(LED_CENTER_23_RED, 0x00);
				break;
			case 6:
				ledSet(LED_CENTER_31_GREEN, 0x00);
				ledSet(LED_CENTER_31_RED, 0x00);
				break;
			case 7:
				ledSet(LED_CENTER_32_GREEN, 0x00);
				ledSet(LED_CENTER_32_RED, 0x00);
				break;
			case 8:
				ledSet(LED_CENTER_33_GREEN, 0x00);
				ledSet(LED_CENTER_33_RED, 0x00);
				break;
			case 9: ledSet(LED_TOP, 0x00); break;
			case 10: ledSet(LED_LEFT, 0x00); break;
			case 11: ledSet(LED_RIGHT, 0x00); break;
			case 12: ledSet(LED_BOT, 0x00); break;
			case 13: ledSet(LED_TOP_LEFT_OUTER, 0x00); break;
			case 14: ledSet(LED_TOP_LEFT_INNER, 0x00); break;
			case 15: ledSet(LED_TOP_RIGHT_OUTER, 0x00); break;
			case 16: ledSet(LED_TOP_RIGHT_INNER, 0x00); break;
			case 17: ledSet(LED_BOT_LEFT_OUTER, 0x00); break;
			case 18: ledSet(LED_BOT_LEFT_INNER, 0x00); break;
			case 19: ledSet(LED_BOT_RIGHT_OUTER, 0x00); break;
			case 20: ledSet(LED_BOT_RIGHT_INNER, 0x00); break;
		}
		countdown = 5;
	}
}

//-----------------------------------------------------------------------------
// Program: Sonar

void sonarInit()
{
	// Turn all LEDs off
	ledSetAll(0x00);
}

// Calculate the absolute difference between two angles, each given as a number
// between 0 (inclusive, corresponds to 0°) and 256 (exclusive, corresponds to
// 360°).
static inline uint8_t sonarAngleDiff(uint8_t angle1, uint8_t angle2)
{
	uint8_t diff = angle1 >= angle2 ? angle1 - angle2 : angle2 - angle1;
	if(diff > 127) diff = 255 - diff;
	return diff;
}

// Converts an angle into a brightness value
// Everything above 32 (45°) becomes dark, 0° is maximum brightness.
static inline uint8_t sonarBrightness(uint8_t angle)
{
	return angle <= 32 ? (32 - angle) * 8 : 0;
}

void sonarUpdate(uint16_t clk, InputEvent events[NUM_SENSORS])
{
	// Angle of the sonar probe vector (256 corresponds to 360°)
	static uint8_t angle = 0;
	
	// Increment angle
	angle++;
	
	// Determine brightness at angles 0°, 45°,..., 315°
	uint8_t brightness0 = sonarBrightness(sonarAngleDiff(angle, 0));
	uint8_t brightness45 = sonarBrightness(sonarAngleDiff(angle, 32));
	uint8_t brightness90 = sonarBrightness(sonarAngleDiff(angle, 64));
	uint8_t brightness135 = sonarBrightness(sonarAngleDiff(angle, 96));
	uint8_t brightness180 = sonarBrightness(sonarAngleDiff(angle, 128));
	uint8_t brightness225 = sonarBrightness(sonarAngleDiff(angle, 160));
	uint8_t brightness270 = sonarBrightness(sonarAngleDiff(angle, 192));
	uint8_t brightness315 = sonarBrightness(sonarAngleDiff(angle, 224));
	ledSet(LED_CENTER_22_RED, 0xff);
	ledSet(LED_CENTER_22_GREEN, 0xff);
	ledSet(LED_CENTER_33_RED, brightness0);
	ledSet(LED_CENTER_33_GREEN, brightness0);
	ledSet(LED_RIGHT, brightness0);
	ledSet(LED_CENTER_23_RED, brightness45);
	ledSet(LED_CENTER_23_GREEN, brightness45);
	ledSet(LED_TOP_RIGHT_INNER, brightness45);
	ledSet(LED_TOP_RIGHT_OUTER, brightness45);
	ledSet(LED_CENTER_13_RED, brightness90);
	ledSet(LED_CENTER_13_GREEN, brightness90);
	ledSet(LED_TOP, brightness90);
	ledSet(LED_CENTER_12_RED, brightness135);
	ledSet(LED_CENTER_12_GREEN, brightness135);
	ledSet(LED_TOP_LEFT_INNER, brightness135);
	ledSet(LED_TOP_LEFT_OUTER, brightness135);
	ledSet(LED_CENTER_11_RED, brightness180);
	ledSet(LED_CENTER_11_GREEN, brightness180);
	ledSet(LED_LEFT, brightness180);
	ledSet(LED_CENTER_21_RED, brightness225);
	ledSet(LED_CENTER_21_GREEN, brightness225);
	ledSet(LED_BOT_LEFT_INNER, brightness225);
	ledSet(LED_BOT_LEFT_OUTER, brightness225);
	ledSet(LED_CENTER_31_RED, brightness270);
	ledSet(LED_CENTER_31_GREEN, brightness270);
	ledSet(LED_BOT, brightness270);
	ledSet(LED_CENTER_32_RED, brightness315);
	ledSet(LED_CENTER_32_GREEN, brightness315);
	ledSet(LED_BOT_RIGHT_INNER, brightness315);
	ledSet(LED_BOT_RIGHT_OUTER, brightness315);
}

//-----------------------------------------------------------------------------
// Program: Fireplace

void fireplaceInit()
{
	// Turn all LEDs off
	ledSetAll(0x00);
}

void fireplaceUpdate(uint16_t clk, InputEvent events[NUM_SENSORS])
{
	static uint8_t delay = 0;
	static uint8_t intensities[8] = {125, 125, 125, 125, 125, 125, 125, 125};
	
	if(delay > 0)
	{
		delay--;
		return;
	}
	delay = 10;
	
	for(uint8_t i = 0; i < 8; i++)
	{
		switch(random() % 3)
		{
			case 0: if(intensities[i] >= 10) intensities[i] -= 5; break;
			case 2: if(intensities[i] <= 245) intensities[i] += 5; break;
		}
	}
	
	ledSet(LED_CENTER_22_RED, 0xff);
	
	ledSet(LED_CENTER_11_GREEN, intensities[0] / 2);
	ledSet(LED_CENTER_11_RED, intensities[0]);
	ledSet(LED_LEFT, intensities[0] / 3);
	
	ledSet(LED_CENTER_12_GREEN, intensities[1] / 2);
	ledSet(LED_CENTER_12_RED, intensities[1]);
	ledSet(LED_TOP_LEFT_INNER, intensities[1] / 3);
	ledSet(LED_TOP_LEFT_OUTER, intensities[1] / 4);
	
	ledSet(LED_CENTER_13_GREEN, intensities[2] / 2);
	ledSet(LED_CENTER_13_RED, intensities[2]);
	ledSet(LED_TOP, intensities[2] / 3);
	
	ledSet(LED_CENTER_23_GREEN, intensities[3] / 2);
	ledSet(LED_CENTER_23_RED, intensities[3]);
	ledSet(LED_TOP_RIGHT_INNER, intensities[3] / 3);
	ledSet(LED_TOP_RIGHT_OUTER, intensities[3] / 4);
	
	ledSet(LED_CENTER_33_GREEN, intensities[4] / 2);
	ledSet(LED_CENTER_33_RED, intensities[4]);
	ledSet(LED_RIGHT, intensities[4] / 3);
	
	ledSet(LED_CENTER_32_GREEN, intensities[5] / 2);
	ledSet(LED_CENTER_32_RED, intensities[5]);
	ledSet(LED_BOT_RIGHT_INNER, intensities[5] / 3);
	ledSet(LED_BOT_RIGHT_OUTER, intensities[5] / 4);
	
	ledSet(LED_CENTER_31_GREEN, intensities[6] / 2);
	ledSet(LED_CENTER_31_RED, intensities[6]);
	ledSet(LED_BOT, intensities[6] / 3);
	
	ledSet(LED_CENTER_21_GREEN, intensities[7] / 2);
	ledSet(LED_CENTER_21_RED, intensities[7]);
	ledSet(LED_BOT_LEFT_INNER, intensities[7] / 3);
	ledSet(LED_BOT_LEFT_OUTER, intensities[7] / 4);
}

//-----------------------------------------------------------------------------
// Program: Traffic Light

void trafficLightInit()
{
	// Turn all LEDs off
	ledSetAll(0x00);
	// Cars get green
	ledSet(LED_CENTER_11_GREEN, 0xff);
	// Pedestrians get red
	ledSet(LED_CENTER_21_RED, 0xff);
	// Button indicator
	ledSet(LED_BOT, 0x22);
}

void trafficLightUpdate(uint16_t clk, InputEvent events[NUM_SENSORS])
{
	static uint8_t phase = 0, delay = 0;
	
	// Simulate car traffic
	static uint8_t car = 0;
	if(car > 0) car--;
	if((car & 0xf) == 0)
	{
		uint8_t c = (uint8_t)(car >> 4);
		ledSet(LED_LEFT, c == 3 ? 0xff : 0x00);
		ledSet(LED_TOP_LEFT_INNER, c == 2 ? 0xff : 0x00);
		ledSet(LED_TOP, c == 1 ? 0xff : 0x00);
	}
	
	// Wait for delay
	if(delay > 0)
	{
		// Simulate pedestrian
		if(phase == 4 && (delay & 31) == 31)
		{
			uint8_t p = delay >> 5;
			ledSet(LED_BOT_RIGHT_INNER, p == 6 ? 0xff : 0x00);
			ledSet(LED_CENTER_32_RED, p == 5 ? 0xff : 0x00);
			ledSet(LED_CENTER_32_GREEN, p == 5 ? 0xff : 0x00);
			ledSet(LED_CENTER_22_RED, p == 4 ? 0xff : 0x00);
			ledSet(LED_CENTER_22_GREEN, p == 4 ? 0xff : 0x00);
			ledSet(LED_CENTER_12_RED, p == 3 ? 0xff : 0x00);
			ledSet(LED_CENTER_12_GREEN, p == 3 ? 0xff : 0x00);
			ledSet(LED_TOP_LEFT_INNER, p == 2 ? 0xff : 0x00);
		}
		delay--;
		return;
	}
	
	switch(phase)
	{
		case 0:
			// Launch a new car
			if(car == 0 && random() < 5) car = 0x3f;
			// Has pedestrian pushed button?
			if(events[SENSOR_BOTTOM] == EVENT_PRESS)
			{
				events[SENSOR_BOTTOM] = EVENT_NONE;
				ledSet(LED_BOT, 0xff);
				phase = 1;
				delay = 70;
			}
			break;
		case 1:
			// Switch to yellow for cars
			ledSet(LED_CENTER_11_GREEN, 0x00);
			ledSet(LED_CENTER_12_RED, 0xcc);
			ledSet(LED_CENTER_12_GREEN, 0xff);
			phase = 2;
			delay = 70;
			break;
		case 2:
			// Switch to red for cars
			ledSet(LED_CENTER_12_RED, 0x00);
			ledSet(LED_CENTER_12_GREEN, 0x00);
			ledSet(LED_CENTER_13_RED, 0xff);
			phase = 3;
			delay = 70;
			break;
		case 3:
			// Switch to green for pedestrians
			ledSet(LED_CENTER_21_RED, 0x00);
			ledSet(LED_CENTER_31_GREEN, 0xff);
			ledSet(LED_BOT, 0x22);
			phase = 4;
			delay = 255;
			break;
		case 4:
			// Switch to red for pedestrians
			ledSet(LED_CENTER_31_GREEN, 0x00);
			ledSet(LED_CENTER_21_RED, 0xff);
			phase = 5;
			delay = 70;
			break;
		case 5:
			// Switch to red-yellow for cars
			ledSet(LED_CENTER_12_RED, 0xcc);
			ledSet(LED_CENTER_12_GREEN, 0xff);
			phase = 6;
			delay = 70;
			break;
		case 6:
			// Switch to green for cars
			ledSet(LED_CENTER_13_RED, 0x00);
			ledSet(LED_CENTER_12_RED, 0x00);
			ledSet(LED_CENTER_12_GREEN, 0x00);
			ledSet(LED_CENTER_11_GREEN, 0xff);
			phase = 0;
			break;
	}
}

//-----------------------------------------------------------------------------
// Program: Supernova

void supernovaInit()
{
	// Turn all LEDs off
	ledSetAll(0x00);
}

void supernovaUpdate(uint16_t clk, InputEvent events[NUM_SENSORS])
{
	static uint8_t delay = 0, stage = 0;
	if(delay > 0)
	{
		delay--;
		return;
	}
	delay = 10;
	stage = (stage + 1) % 4;
	ledSet(LED_CENTER_22_RED, stage == 0 ? 0xff : 0x00);
	ledSet(LED_CENTER_12_GREEN, stage == 1 ? 0xff : 0x00);
	ledSet(LED_CENTER_12_RED, stage == 1 ? 0xff : 0x00);
	ledSet(LED_CENTER_21_GREEN, stage == 1 ? 0xff : 0x00);
	ledSet(LED_CENTER_21_RED, stage == 1 ? 0xff : 0x00);
	ledSet(LED_CENTER_23_GREEN, stage == 1 ? 0xff : 0x00);
	ledSet(LED_CENTER_23_RED, stage == 1 ? 0xff : 0x00);
	ledSet(LED_CENTER_32_GREEN, stage == 1 ? 0xff : 0x00);
	ledSet(LED_CENTER_32_RED, stage == 1 ? 0xff : 0x00);
	ledSet(LED_CENTER_13_GREEN, stage == 2 ? 0xff : 0x00);
	ledSet(LED_CENTER_13_RED, stage == 2 ? 0xff : 0x00);
	ledSet(LED_CENTER_11_GREEN, stage == 2 ? 0xff : 0x00);
	ledSet(LED_CENTER_11_RED, stage == 2 ? 0xff : 0x00);
	ledSet(LED_CENTER_31_GREEN, stage == 2 ? 0xff : 0x00);
	ledSet(LED_CENTER_31_RED, stage == 2 ? 0xff : 0x00);
	ledSet(LED_CENTER_33_GREEN, stage == 2 ? 0xff : 0x00);
	ledSet(LED_CENTER_33_RED, stage == 2 ? 0xff : 0x00);
	ledSet(LED_TOP_LEFT_INNER,  stage == 2 ? 0xff : 0x00);
	ledSet(LED_TOP_RIGHT_INNER, stage == 2 ? 0xff : 0x00);
	ledSet(LED_BOT_LEFT_INNER, stage == 2 ? 0xff : 0x00);
	ledSet(LED_BOT_RIGHT_INNER, stage == 2 ? 0xff : 0x00);
	ledSet(LED_TOP, stage == 3 ? 0xff : 0x00);
	ledSet(LED_LEFT, stage == 3 ? 0xff : 0x00);
	ledSet(LED_RIGHT, stage == 3 ? 0xff : 0x00);
	ledSet(LED_BOT, stage == 3 ? 0xff : 0x00);
	ledSet(LED_TOP_LEFT_OUTER, stage == 3 ? 0xff : 0x00);
	ledSet(LED_TOP_RIGHT_OUTER, stage == 3 ? 0xff : 0x00);
	ledSet(LED_BOT_LEFT_OUTER, stage == 3 ? 0xff : 0x00);
	ledSet(LED_BOT_RIGHT_OUTER, stage == 3 ? 0xff : 0x00);
}

//-----------------------------------------------------------------------------
// Program: Tic Tac Toe

// Implements a single player Tic Tac Toe game (human vs computer). 

/**
 * @brief Universal Constants
 * @details Different subsets of these are used in different contexts:
 * - The state of a cell on the board (TTT_NONE, TTT_HUMAN, TTT_COMPUTER)
 * - The outcome of a game, i.e. who won (all four constants)
 * - Identifying a player, e.g. whose turn is it (TTT_HUMAN, TTT_COMPUTER)
 */
typedef enum
{
	TTT_NONE = 0b00,
	TTT_HUMAN = 0b01,
	TTT_COMPUTER = 0b10,
	TTT_DRAW = 0b11
} Ttt;

/**
 * @brief Stores the state of a Tic Tac Toe game
 * @details Use the tttGame*() functions to access it.
 */
typedef struct
{
	/**
	 * @brief State of the board
	 * @details Each cell occupies two bits and has values TTT_NONE, TTT_HUMAN,
	 * or TTT_COMPUTER. The top left cell is in board[1:0], the top center in
	 * board[3:2] and so on. 
	 */
	uint32_t board;
	
	/**
	 * @brief Number of empty spaces on the board
	 */
	uint8_t spaces;
	
	/**
	 * @brief Winner of the game
	 * @details If the game isn't over, this is TTT_NONE. Otherwise it is one of
	 * TTT_HUMAN, TTT_COMPUTER, and TTT_DRAW. 
	 */
	uint8_t winner;
} TttGame;

/**
 * @brief Initialise a new game
 * @param game Pointer to the game structure. 
 */
static inline void tttGameInit(TttGame* game)
{
	game->board = ((uint32_t)TTT_NONE << 0) |
		((uint32_t)TTT_NONE << 2) | ((uint32_t)TTT_NONE << 4) |
		((uint32_t)TTT_NONE << 6) | ((uint32_t)TTT_NONE << 8) |
		((uint32_t)TTT_NONE << 10) | ((uint32_t)TTT_NONE << 12) |
		((uint32_t)TTT_NONE << 14) | ((uint32_t)TTT_NONE << 16);
	game->spaces = 9;
	game->winner = TTT_NONE;
}

/**
 * @brief Access a cell
 * @param game Pointer to the game structure. 
 * @param position The position in question. Must be in 0..8. 
 * @return Returns the contents of the given cell. This may be TTT_NONE,
 * TTT_HUMAN, or TTT_COMPUTER. 
 */
static inline Ttt tttGameAt(const TttGame* game, uint8_t position)
{
	assert(position < 9);
	return (game->board >> (2 * position)) & 0b11;
}

/**
 * @brief The number of free spaces on the board
 * @param game Pointer to the game structure. 
 * @return Returns the number of free spaces left on the board. 
 */
static inline uint8_t tttGameFreeSpaces(const TttGame* game)
{
	return game->spaces;
}

/**
 * @brief Winner of the game
 * @param game Pointer to the game structure. 
 * @return Returns the winner of the game (TTT_HUMAN or TTT_COMPUTER) or
 * TTT_DRAW if the game ended in a draw or TTT_NONE if the game is still going.
 */
static inline Ttt tttGameWinner(const TttGame* game)
{
	return game->winner;
}

/**
 * @brief Make a move
 * @param game Pointer to the game structure. 
 * @param player The player who moves. 
 * @param The position where the player moves. Must be 0..8. 
 */
static void tttGameMove(TttGame* game, Ttt player, uint8_t position)
{
	assert(player == TTT_HUMAN || player == TTT_COMPUTER);
	assert(position < 9);
	
	// Check if move is valid (onto an empty cell and game is not finished)
	assert(game->winner == TTT_NONE);
	assert(((game->board >> (2 * position)) & 0b11) == TTT_NONE);
	
	// Make the move
	game->board |= (uint32_t)player << (2 * position);
	game->spaces--;
	
	// Re-calculate winner: The player who moved might have won
	uint32_t p = player == TTT_HUMAN ?
		((uint32_t)TTT_HUMAN << 0) | ((uint32_t)TTT_HUMAN << 2) |
		((uint32_t)TTT_HUMAN << 4) | ((uint32_t)TTT_HUMAN << 6) |
		((uint32_t)TTT_HUMAN << 8) | ((uint32_t)TTT_HUMAN << 10) |
		((uint32_t)TTT_HUMAN << 12) | ((uint32_t)TTT_HUMAN << 14) |
		((uint32_t)TTT_HUMAN << 16) :
		((uint32_t)TTT_COMPUTER << 0) | ((uint32_t)TTT_COMPUTER << 2) |
		((uint32_t)TTT_COMPUTER << 4) | ((uint32_t)TTT_COMPUTER << 6) |
		((uint32_t)TTT_COMPUTER << 8) | ((uint32_t)TTT_COMPUTER << 10) |
		((uint32_t)TTT_COMPUTER << 12) | ((uint32_t)TTT_COMPUTER << 14) |
		((uint32_t)TTT_COMPUTER << 16);
	switch(position)
	{
		case 0: // top left
			if
			(
				(game->board & 0b000000000000111111) == (p & 0b000000000000111111) ||
				(game->board & 0b000011000011000011) == (p & 0b000011000011000011) ||
				(game->board & 0b110000001100000011) == (p & 0b110000001100000011)
			)
				game->winner = (uint8_t)player;
			break;
		case 1: // top center
			if
			(
				(game->board & 0b000000000000111111) == (p & 0b000000000000111111) ||
				(game->board & 0b001100001100001100) == (p & 0b001100001100001100)
			)
				game->winner = (uint8_t)player;
			break;
		case 2: // top right
			if
			(
				(game->board & 0b000000000000111111) == (p & 0b000000000000111111) ||
				(game->board & 0b110000110000110000) == (p & 0b110000110000110000) ||
				(game->board & 0b000011001100110000) == (p & 0b000011001100110000)
			)
				game->winner = (uint8_t)player;
			break;
		case 3: // middle left
			if
			(
				(game->board & 0b000011000011000011) == (p & 0b000011000011000011) ||
				(game->board & 0b000000111111000000) == (p & 0b000000111111000000)
			)
				game->winner = (uint8_t)player;
			break;
		case 4: // middle center
			if
			(
				(game->board & 0b000000111111000000) == (p & 0b000000111111000000) ||
				(game->board & 0b001100001100001100) == (p & 0b001100001100001100) ||
				(game->board & 0b110000001100000011) == (p & 0b110000001100000011) || 
				(game->board & 0b000011001100110000) == (p & 0b000011001100110000)
			)
				game->winner = (uint8_t)player;
			break;
		case 5: // middle right
			if
			(
				(game->board & 0b110000110000110000) == (p & 0b110000110000110000) ||
				(game->board & 0b000000111111000000) == (p & 0b000000111111000000)
			)
				game->winner = (uint8_t)player;
			break;
		case 6: // bottom left
			if
			(
				(game->board & 0b111111000000000000) == (p & 0b111111000000000000) ||
				(game->board & 0b000011000011000011) == (p & 0b000011000011000011) ||
				(game->board & 0b000011001100110000) == (p & 0b000011001100110000)
			)
				game->winner = (uint8_t)player;
			break;
		case 7: // bottom center
			if
			(
				(game->board & 0b111111000000000000) == (p & 0b111111000000000000) ||
				(game->board & 0b001100001100001100) == (p & 0b001100001100001100)
			)
				game->winner = (uint8_t)player;
			break;
		case 8: // bottom right
			if
			(
				(game->board & 0b111111000000000000) == (p & 0b111111000000000000) ||
				(game->board & 0b110000110000110000) == (p & 0b110000110000110000) ||
				(game->board & 0b110000001100000011) == (p & 0b110000001100000011)
			)
				game->winner = (uint8_t)player;
			break;
	}
	// If not winner, the game could be a draw
	if(game->winner == TTT_NONE && game->spaces == 0)
		game->winner = TTT_DRAW;
}

/**
 * @brief Print the current state of a game
 * @details Helper function for debugging.
 * @param game Pointer to the game structure. 
 */
static void tttGamePrint(const TttGame* game)
{
	const char* win;
	for(uint8_t i = 0; i < 9; i++)
	{
		if(i % 3 == 0) printf("\t");
		switch(tttGameAt(game, i))
		{
			case TTT_NONE: printf("- "); break;
			case TTT_HUMAN: printf("H "); break;
			case TTT_COMPUTER: printf("C "); break;
			default: break;
		}
		if(i % 3 == 2) printf("\n");
	}
	switch(tttGameWinner(game))
	{
		case TTT_NONE: win = "none yet"; break;
		case TTT_HUMAN: win = "human"; break;
		case TTT_COMPUTER: win = "computer"; break;
		case TTT_DRAW: win = "draw"; break;
	}
	printf("\tFree spaces: %u, Winner: %s\n", tttGameFreeSpaces(game), win);
}

/**
 * @brief Game data
 * @details Collects all status information about the game
 */
static struct
{
	// State
	enum
	{
		// Waiting for player to make a move
		TTT_PLAYERS_TURN,
		// Computer is making a move
		TTT_COMPUTERS_TURN,
		// Game has ended, animation playing
		TTT_GAME_ENDED,
		/// Waiting for button press to exit
		TTT_TERMINATE
	} state;
	
	// Game struct
	TttGame game;
	
	// Cursor position
	uint8_t cursor;
	
	// Delay counter (counts down, delay ends when 0 is reached)
	uint8_t delay;
} ttt;

/**
 * @brief Set a bi-color LED on the board
 * @param position Position of the cell. Must be in 0..8. 
 * @param red Turn the red LED on iff true. 
 * @param green Turn the green LED on iff true.
 */
static inline void tttSetLed(uint8_t position, bool red, bool green)
{
	switch(position)
	{
		case 0:
			ledSet(LED_CENTER_11_RED, red ? 0xff : 0x00);
			ledSet(LED_CENTER_11_GREEN, green ? 0xff : 0x00);
			break;
		case 1:
			ledSet(LED_CENTER_12_RED, red ? 0xff : 0x00);
			ledSet(LED_CENTER_12_GREEN, green ? 0xff : 0x00);
			break;
		case 2:
			ledSet(LED_CENTER_13_RED, red ? 0xff : 0x00);
			ledSet(LED_CENTER_13_GREEN, green ? 0xff : 0x00);
			break;
		case 3:
			ledSet(LED_CENTER_21_RED, red ? 0xff : 0x00);
			ledSet(LED_CENTER_21_GREEN, green ? 0xff : 0x00);
			break;
		case 4:
			ledSet(LED_CENTER_22_RED, red ? 0xff : 0x00);
			ledSet(LED_CENTER_22_GREEN, green ? 0xff : 0x00);
			break;
		case 5:
			ledSet(LED_CENTER_23_RED, red ? 0xff : 0x00);
			ledSet(LED_CENTER_23_GREEN, green ? 0xff : 0x00);
			break;
		case 6:
			ledSet(LED_CENTER_31_RED, red ? 0xff : 0x00);
			ledSet(LED_CENTER_31_GREEN, green ? 0xff : 0x00);
			break;
		case 7:
			ledSet(LED_CENTER_32_RED, red ? 0xff : 0x00);
			ledSet(LED_CENTER_32_GREEN, green ? 0xff : 0x00);
			break;
		case 8:
			ledSet(LED_CENTER_33_RED, red ? 0xff : 0x00);
			ledSet(LED_CENTER_33_GREEN, green ? 0xff : 0x00);
			break;
	}
}

/**
 * @brief Make a move for the computer
 * @details The computer does not play optimally (where would be the fun in
 * that?) Instead, it just makes a random move that does not immediately result
 * in defeat. 
 * @param game Pointer to the game structure. 
 */
static void tttComputerMove(TttGame* game)
{
	// Check if computer can win in one move
	for(uint8_t i = 0; i < 9; i++)
	{
		if(tttGameAt(game, i) == TTT_NONE)
		{
			TttGame copy = *game;
			tttGameMove(&copy, TTT_COMPUTER, i);
			if(tttGameWinner(&copy) == TTT_COMPUTER)
			{
				tttGameMove(game, TTT_COMPUTER, i);
				tttSetLed(i, true, false);
				printf("Computer moved to %u for a win.\n", i);
				return;
			}
		}
	}
	
	// Check if computer can avoid defeat with this move
	for(uint8_t i = 0; i < 9; i++)
	{
		if(tttGameAt(game, i) == TTT_NONE)
		{
			TttGame copy = *game;
			tttGameMove(&copy, TTT_HUMAN, i);
			if(tttGameWinner(&copy) == TTT_HUMAN)
			{
				tttGameMove(game, TTT_COMPUTER, i);
				tttSetLed(i, true, false);
				printf("Computer moved to %u to prevent a loss.\n", i);
				return;
			}
		}
	}
	
	// Move on a random space
	uint8_t r = random() % tttGameFreeSpaces(game);
	for(uint8_t i = 0; i < 9; i++)
	{
		if(tttGameAt(game, i) == TTT_NONE)
		{
			if(r == 0)
			{
				tttGameMove(game, TTT_COMPUTER, i);
				tttSetLed(i, true, false);
				printf("Computer moved to %u randomly.\n", i);
				break;
			}
			else
				r--;
		}
	}
}

void tttInit()
{
	ttt.state = TTT_PLAYERS_TURN;
	tttGameInit(&ttt.game);
	ttt.cursor = 0;
	
	ledSetAll(0x00);
}

void tttUpdate(uint16_t clk, InputEvent events[NUM_SENSORS])
{
	switch(ttt.state)
	{
		case TTT_PLAYERS_TURN:
			// Move cursor
			if(events[SENSOR_LEFT] == EVENT_PRESS)
			{
				for(uint8_t i = (ttt.cursor + 8) % 9; i != ttt.cursor; i = (i + 8) % 9)
				{
					if(tttGameAt(&ttt.game, i) == TTT_NONE)
					{
						tttSetLed(ttt.cursor, false, false);
						ttt.cursor = i;
						break;
					}
				}
			}
			if(events[SENSOR_RIGHT] == EVENT_PRESS)
			{
				for(uint8_t i = (ttt.cursor + 1) % 9; i != ttt.cursor; i = (i + 1) % 9)
				{
					if(tttGameAt(&ttt.game, i) == TTT_NONE)
					{
						tttSetLed(ttt.cursor, false, false);
						ttt.cursor = i;
						break;
					}
				}
			}
			// Blink cursor
			if(clk % 32 < 16) tttSetLed(ttt.cursor, true, true);
			else tttSetLed(ttt.cursor, false, false);
			// Select cell
			if(events[SENSOR_TOP] == EVENT_PRESS)
			{
				tttGameMove(&ttt.game, TTT_HUMAN, ttt.cursor);
				tttSetLed(ttt.cursor, false, true);
				printf("Human moved to %u.\n", ttt.cursor);
				tttGamePrint(&ttt.game);
				// Check if game has ended
				if(tttGameWinner(&ttt.game) != TTT_NONE)
				{
					ttt.state = TTT_GAME_ENDED;
					ttt.delay = 100;
				}
				else
				{
					ttt.state = TTT_COMPUTERS_TURN;
					ttt.delay = 100;
				}
			}
			break;
		case TTT_COMPUTERS_TURN:
			// Delay while "thinking"
			if(ttt.delay > 0)
			{
				uint8_t l = ttt.delay > 50 ? 5 * (100 - ttt.delay) : 5 * ttt.delay;
				ledSet(LED_TOP, l); ledSet(LED_BOT, l);
				ledSet(LED_LEFT, l); ledSet(LED_RIGHT, l);
				ledSet(LED_TOP_LEFT_OUTER, l); ledSet(LED_TOP_RIGHT_OUTER, l);
				ledSet(LED_BOT_LEFT_OUTER, l); ledSet(LED_BOT_RIGHT_OUTER, l);
				ttt.delay--;
			}
			else
			{
				// Turn off outer LEDs
				ledSet(LED_TOP, 0); ledSet(LED_BOT, 0);
				ledSet(LED_LEFT, 0); ledSet(LED_RIGHT, 0);
				ledSet(LED_TOP_LEFT_OUTER, 0); ledSet(LED_TOP_RIGHT_OUTER, 0);
				ledSet(LED_BOT_LEFT_OUTER, 0); ledSet(LED_BOT_RIGHT_OUTER, 0);
				// Make a move
				tttComputerMove(&ttt.game);
				tttGamePrint(&ttt.game);
				// Check if game has ended
				if(tttGameWinner(&ttt.game) != TTT_NONE)
				{
					ttt.state = TTT_GAME_ENDED;
					ttt.delay = 100;
				}
				else
				{
					for(uint8_t i = 0; i < 9; i++)
					{
						if(tttGameAt(&ttt.game, i) == TTT_NONE)
						{
							ttt.cursor = i;
							break;
						}
					}
					ttt.state = TTT_PLAYERS_TURN;
				}
			}
			break;
		case TTT_GAME_ENDED:
			if(ttt.delay > 0)
			{
				uint8_t l = (ttt.delay / 5) % 8;
				ledSet(LED_TOP, l == 0 ? 0xff : 0x00);
				ledSet(LED_TOP_LEFT_OUTER, l == 1 ? 0xff : 0x00);
				ledSet(LED_LEFT, l == 2 ? 0xff : 0x00);
				ledSet(LED_BOT_LEFT_OUTER, l == 3 ? 0xff : 0x00);
				ledSet(LED_BOT, l == 4 ? 0xff : 0x00);
				ledSet(LED_BOT_RIGHT_OUTER, l == 5 ? 0xff : 0x00);	
				ledSet(LED_RIGHT, l == 6 ? 0xff : 0x00);
				ledSet(LED_TOP_RIGHT_OUTER, l == 7 ? 0xff : 0x00);
				ttt.delay--;
			}
			else
			{
				// Turn off outer LEDs
				ledSet(LED_TOP, 0); ledSet(LED_BOT, 0);
				ledSet(LED_LEFT, 0); ledSet(LED_RIGHT, 0);
				ledSet(LED_TOP_LEFT_OUTER, 0); ledSet(LED_TOP_RIGHT_OUTER, 0);
				ledSet(LED_BOT_LEFT_OUTER, 0); ledSet(LED_BOT_RIGHT_OUTER, 0);
				// Wait for any button press to exit program
				ttt.state = TTT_TERMINATE;
			}
			break;
		case TTT_TERMINATE:
			// Exit function without clearing events
			return;
	}
	// Clear events
	events[SENSOR_LEFT] = EVENT_NONE;
	events[SENSOR_RIGHT] = EVENT_NONE;
	events[SENSOR_TOP] = EVENT_NONE;
	events[SENSOR_BOTTOM] = EVENT_NONE;
}

//-----------------------------------------------------------------------------

/**
 * @brief Array containing all implemented programs
 */
const Program PROGRAMS[] = {
	{"Twinkle, twinkle...", twinkleInit, twinkleUpdate},
	{"Sonar", sonarInit, sonarUpdate},
	{"Fireplace", fireplaceInit, fireplaceUpdate},
	{"Traffic Light", trafficLightInit, trafficLightUpdate},
	{"Supernova", supernovaInit, supernovaUpdate},
	{"Tic Tac Toe", tttInit, tttUpdate}
};

// Not counting special programs (Supernova and Tic Tac Toe)
const uint8_t NUM_PROGRAMS = (sizeof(PROGRAMS) / sizeof(Program)) - 2;
