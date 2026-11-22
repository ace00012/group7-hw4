#include <iostream>
#include "bowling_frame.h"
#include <random>

using namespace std;

std::random_device dev_main;
std::mt19937 rng_main(dev_main());

int current_game_total(Bowling_Frame * first_frame)
{
	Bowling_Frame * temp = first_frame;
	int game_total = 0;
	while(temp)
	{
		game_total += temp->frame_score();
		temp = temp->next_frame();
	}
	return game_total;	
}

int main(int argc, char * argv[])
{
	//Check the correct number of arguments when running the program in the command line to make sure that the user has provided the number of players as an argument
	if (argc < 2)
	{
		cout << "Error: Please provide the number of players within command line." << endl;
		return 1;
	}

	// get number of players input
	int num_players;
	try {
		num_players = stoi(argv[1]);
	} catch(const logic_error&) {
		cout << "Usage: ./a.out <num_players>" << endl;
		exit(0);
	}
	if (num_players <= 0)
	{
		cout << "Error: Number of players must be greater than 0." << endl;
		return 1;
	}
	
	//Print the number of players for the program
	cout << "Player Count is: " << num_players << endl;

	//Create the dynamic array Bowling Frame Pointers from the user input (there will be 1 per player, the 2 asterisks are for the pointer to the pointer)
	Bowling_Frame ** player_frames = new Bowling_Frame*[num_players];

	for (int p = 0; p < num_players; p++)
	{
		//There will be 10 frames per player, so create a linked list of 10 frames for each player
		Bowling_Frame * head = new Bowling_Frame(1);
		player_frames[p] = head;

		//make a pointer to the current frame for each player, starting with the head of the linked list
		Bowling_Frame * current_frame = head;
		for (int f = 2; f <= 10; ++f)
		{
			//the pointer next_frame will point to the next frame in the linked list, and the current frame's next_frame pointer will be set to point to this new frame
			Bowling_Frame * next_frame = new Bowling_Frame(f);
			current_frame->next_frame(next_frame);
			next_frame->prev_frame(current_frame); // set the previous frame pointer of the new frame to point to the current frame, that way we now have a forward and backward linked list of frames for each player
			current_frame = next_frame; // move the current frame pointer to the new frame for the next iteration of the loop
		}

		//roll/update scores for each frame for the current player
		for (int score_per_player = 0; score_per_player < 25; ++score_per_player)
		{
			player_frames[p]->update_scores(); //call to the update_scores() method in bowling_frame.cpp and place it in the heap for each player's frame scores
		}

		//print every frame and score for the player, and then print their final game score
		Bowling_Frame * print_current_frame = player_frames[p];
		while (print_current_frame != nullptr)
		{
			cout << "Frame " << print_current_frame->frame_num() << ": " << endl
				<< "	Score 1: " << print_current_frame->score1() << endl;
				<< "	Score 2: " << print_current_frame->score2() << endl;
			print_current_frame = print_current_frame->next_frame();
		}

		cout << "Total Game Score for Player " << (p + 1) << ": " << current_game_total(player_frames[p]) << endl;

		for (int p = 0; p < num_players; ++p)
		{
			Bowling_Frame * current_frame = player_frames[p];
			while (current_frame != nullptr)
			{
				Bowling_Frame * next_frame = current_frame->next_frame();
				current_frame->next_frame(nullptr); // set the next_frame pointer of the current frame to nullptr to break the link to the next frame
				current_frame->prev_frame(nullptr); // set the prev_frame pointer of the current frame to nullptr to break the link to the previous frame
				delete current_frame; //delete the current frame to free the memory allocated for it
				current_frame = next_frame; // move to the next frame in the linked list
			}
		}
		delete[] player_frames; //delete the dynamic array of Bowling_Frame pointers to free the memory allocated for it
		return 0;
	}

// Bracketed this out to keep as a reference for later, but not needed for the final program when creating the dynamic array
//	//make frames
//	Bowling_Frame * f1 = new Bowling_Frame(1);
//	Bowling_Frame * f2 = new Bowling_Frame(2);
//	Bowling_Frame * f3 = new Bowling_Frame(3);
//
//	//link frames together
//	f1->next_frame(f2);
//
//	f2->next_frame(f3);
//	f2->prev_frame(f1);
//
//	f3->prev_frame(f2);	
//
//	//set frame scores	
//	f1->update_scores();
//	f1->update_scores();
//	cout << "Frame 1 Total: " << current_game_total(f1) << endl;
//
//	f1->update_scores();
//	f1->update_scores();
//	cout << "Frame 1 and 2 Total: " << current_game_total(f1) << endl;
//
//
//	f1->update_scores();
//	f1->update_scores();
//	cout << "Frame 1,2,and 3 Total: " << current_game_total(f1) << endl;
//
//	//print values
//	cout << "Frame " << f1->frame_num() << ": " << endl
//		 << " Score 1: " << f1->score1() << endl
//		 << " Score 2: " << f1->score2() << endl;
//
//	cout << "Frame " << f2->frame_num() << ": " << endl
//	     << " Score 1: " << f2->score1() << endl
//		 << " Score 2: " << f2->score2() << endl;
//
//	cout << "Frame " << f3->frame_num() << ": " << endl
//	     << " Score 1: " << f3->score1() << endl
//		 << " Score 2: " << f3->score2() << endl;
//
//	//iterate through linked list and print values
//	Bowling_Frame * traverse = f1;
//	
//	while(traverse)
//	{
//		cout << "Frame " << traverse->frame_num() << ": " << endl
//		 	 << " Score 1: " << traverse->score1() << endl
//		 	 << " Score 2: " << traverse->score2() << endl;
//
//		traverse = traverse->next_frame();
//	}
//
}
