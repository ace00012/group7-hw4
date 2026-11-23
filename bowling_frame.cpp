#include "bowling_frame.h"
#include <random>

std::random_device dev;
std::mt19937 rng(dev());

Bowling_Frame::Bowling_Frame(int fnum)
{
	score1_ = 0;
	score2_ = 0;
	strike_ = false;
	spare_ = false;
	frame_num_ = fnum;
	frame_score_ = 0;
	bool roll_one_ = false;
	bool roll_two_ = false;

	next_frame_ = NULL;
	prev_frame_ = NULL;

}

Bowling_Frame::~Bowling_Frame()
{
	free(next_frame_);
	free(prev_frame_);
}

Bowling_Frame* Bowling_Frame::next_frame() { return next_frame_; }
void Bowling_Frame::next_frame( Bowling_Frame * new_frame ) { next_frame_ = new_frame; }

Bowling_Frame* Bowling_Frame::prev_frame() { return prev_frame_; }
void Bowling_Frame::prev_frame( Bowling_Frame * new_frame ) { prev_frame_ = new_frame; }

int Bowling_Frame::score1()				{ return score1_; }
void Bowling_Frame::score1( int score )	{ score1_ = score; }

int Bowling_Frame::score2()				{ return score2_; }
void Bowling_Frame::score2( int score )	{ score2_ = score; }

bool Bowling_Frame::strike() 			{ return strike_; }
void Bowling_Frame::strike(bool value )	{ strike_ = value; }

bool Bowling_Frame::spare() 			{ return spare_; }
void Bowling_Frame::spare(bool value )	{ spare_ = value; }

int Bowling_Frame::frame_num()
{
	return frame_num_;
}

int Bowling_Frame::frame_score()
{
	return frame_score_; 
}

void Bowling_Frame::update_scores()
{
	std::uniform_int_distribution<std::mt19937::result_type> dist10(0, 10);

	if (!roll_one_)
	{
		score1_ = 0;//dist10(rng);
		roll_one_ = true;

		if(score1_ == 10) strike_ = true; 
	}
	else if ( !strike_ && !roll_two_ ) 	
	{
		std::uniform_int_distribution<std::mt19937::result_type> distX(0,10 - score1_);
		score2_ = 10;//distX(rng); 
		roll_two_ = true;

		if ((score1_ + score2_) == 10) spare_ = true;
	}
	else if (next_frame_) 	next_frame_->update_scores();

	// bonus point calculation
	if(strike_ || spare_) {
		if(next_frame_) {
			// strike or spare, add points from next roll if not already added
			if(score1_ + score2_ == 10) {
				score2_ += next_frame_->score1_;
			}

			// add second bonus for strikes
			if(strike_ && next_frame_->strike_ && (score2_ == next_frame_->score1_)) {
				// next frame is a strike, so add roll_one_ from frame after next
				if(next_frame_->next_frame_) {
					score2_ += next_frame_->next_frame_->score1_;
				}
			} else if(strike_ && (score2_ == next_frame_->score1_)) {
				// next frame is not a strike, so add roll_one_ and roll_two_
				score2_ += next_frame_->score2_;
			}
		} else {
			// at last frame, give bonus rolls

			// strike: add points for two bonus rolls if not already added
			if(strike_ && score2_ == 0) {
				score2_ +=  10;//dist10(rng);
				
				// add bonus points to frame 9 if applicable
				if((prev_frame_->strike_ || prev_frame_->spare_) && prev_frame_->score2_ != 10 + score2_) prev_frame_->score2_ += 10 + score2_;
				
				// if second strike, pins reset & another set of 10 can be set
				if(score2_ == 10) {
					 score2_ +=  10;//dist10(rng);
				} else {
					// no second strike, do not reset pins
					std::uniform_int_distribution<std::mt19937::result_type> distX(0,10 - score2_);
					score2_ += distX(rng);
				}
			}
			
			// spare: points for one bonus roll
			if(spare_ && score1_ + score2_ == 10)  score2_ +=  dist10(rng);
		}
	}

	frame_score_ = score1_ + score2_;
}


