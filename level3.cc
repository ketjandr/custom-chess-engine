#include "level3.h"
#include <random>

Level3::Level3(Colour colour, const Board &b) : CompPlayer(colour, b)
{
    std::random_device rd;
    std::mt19937 gen(rd());

    // Weights for outcomes 0, 1, and 2
    std::vector<double> weights = {0.1, 0.3, 0.6};

    // Create the weighted distribution
    std::discrete_distribution<> dist(weights.begin(), weights.end());
}

Move Level3::getMoveImplHelp(std::vector<PieceMove> &mymoves)
{
    // Variables for number of each action
    double numAvoidCapture_Capture_Check = 0.0;
    double numAvoidCapture_Capture = 0.0;
    double numAvoidCapture_Check = 0.0;
    double numCapture_Check = 0.0;
    double numAvoidCapture = 0.0;
    double numCapture = 0.0;
    double numCheck = 0.0;
    double numOther = 0.0;

    // looping through mymoves
    for (auto it = mymoves.begin(); it != mymoves.end(); ++it)
    {
        // if action is Avoid Capture, Capture and Check
        if ((*it).lm.action == Action::AvoidCaptureCaptureCheck)
        {
            numAvoidCapture_Capture_Check += 1.0;
        }

        // if action is Avoid Capture and Capture
        else if ((*it).lm.action == Action::AvoidCaptureCapture)
        {
            numAvoidCapture_Capture += 1.0;
        }

        // if action is Avoid Capture and Check
        else if ((*it).lm.action == Action::AvoidCaptureCheck)
        {
            numAvoidCapture_Check += 1.0;
        }

        // if action is Capture and Check
        else if ((*it).lm.action == Action::CaptureCheck)
        {
            numCapture_Check += 1.0;
        }

        // if action is Avoid Capture ONLY
        else if ((*it).lm.action == Action::AvoidCapture)
        {
            numAvoidCapture += 1.0;
        }

        // if action is Capture ONLY
        else if ((*it).lm.action == Action::Capture)
        {
            numCapture += 1.0;
        }

        // if action is Avoid Capture ONLY
        else if ((*it).lm.action == Action::Check)
        {
            numCheck += 1.0;
        }

        // if action is Neither Avoid Capture, Check or Capture
        else
        {
            numOther += 1.0;
        }
    }

    // Calculate weighting for each action type (Gotta make sure denominator not 0)
    double eachAvoidCapture_Capture_Check = (numAvoidCapture_Capture_Check > 0) ? weightAvoidCapture_Capture_Check / numAvoidCapture_Capture_Check : 0;
    double eachAvoidCapture_Capture = (numAvoidCapture_Capture > 0) ? weightAvoidCapture_Capture / numAvoidCapture_Capture : 0;
    double eachAvoidCapture_Check = (numAvoidCapture_Check > 0) ? weightAvoidCapture_Check / numAvoidCapture_Check : 0;
    double eachCapture_Check = (numCapture_Check > 0) ? weightCapture_Check / numCapture_Check : 0;
    double eachAvoidCapture = (numAvoidCapture > 0) ? weightAvoidCapture / numAvoidCapture : 0;
    double eachCapture = (numCapture > 0) ? weightCapture / numCapture : 0;
    double eachCheck = (numCheck > 0) ? weightCheck / numCheck : 0;
    double eachOther = (numOther > 0) ? weightOther / numOther : 0;

    // set up random generator
    std::random_device rd;
    std::mt19937 gen(rd());
    std::vector<double> weights;

    // put in values for the weights
    for (auto it = mymoves.begin(); it != mymoves.end(); ++it)
    {
        // if action is Avoid Capture, Capture and Check
        if ((*it).lm.action == Action::AvoidCaptureCaptureCheck)
        {
            weights.emplace_back(eachAvoidCapture_Capture_Check);
        }

        // if action is Avoid Capture and Capture
        else if ((*it).lm.action == Action::AvoidCaptureCapture)
        {
            weights.emplace_back(eachAvoidCapture_Capture);
        }

        // if action is Avoid Capture and Check
        else if ((*it).lm.action == Action::AvoidCaptureCheck)
        {
            weights.emplace_back(eachAvoidCapture_Check);
        }

        // if action is Capture and Check
        else if ((*it).lm.action == Action::CaptureCheck)
        {
            weights.emplace_back(eachCapture_Check);
        }

        // if action is Avoid Capture ONLY
        else if ((*it).lm.action == Action::AvoidCapture)
        {
            weights.emplace_back(eachAvoidCapture);
        }

        // if action is Capture ONLY
        else if ((*it).lm.action == Action::Capture)
        {
            weights.emplace_back(eachCapture);
        }

        // if action is Avoid Capture ONLY
        else if ((*it).lm.action == Action::Check)
        {
            weights.emplace_back(eachCheck);
        }

        // if action is Neither Avoid Capture, Check or Capture
        else
        {
            weights.emplace_back(eachOther);
        }
    }

    if (mymoves.size() > 0)
    {
        // Create the weighted distribution
        std::discrete_distribution<> dist(weights.begin(), weights.end());
        int randIdx = dist(gen);

        // Create a Move
        Move m{mymoves.at(randIdx).from, mymoves.at(randIdx).lm.to};

        // if legal move is a promotion, update promote_to
        if (mymoves.at(randIdx).lm.activity == Activity::Promotion)
        {
            m.promote_to = mymoves.at(randIdx).lm.promote_to;
        }

        // return
        return m;
    }

    // if all goes wrong
    Move m;
    return m;
}

Move Level3::getMoveImpl(const Board &b)
{
    // Initialize local variables
    int numPieces = pieces.size();
    std::vector<PieceMove> mymoves;

    for (int i = 0; i < numPieces; ++i)
    {
        // Variables for number of each action
        double numAvoidCapture_Capture_Check = 0.0;
        double numAvoidCapture_Capture = 0.0;
        double numAvoidCapture_Check = 0.0;
        double numCapture_Check = 0.0;
        double numAvoidCapture = 0.0;
        double numCapture = 0.0;
        double numCheck = 0.0;
        double numOther = 0.0;

        // local variables
        Position from = positions.at(i);
        Piece *mypiece = pieces[i];
        auto OriginalLegalMoves = mypiece->getLegalMoves(from, b);
        std::vector<LegalMove> mylegalmoves;

        // initializing mylegalmoves
        for (auto it = OriginalLegalMoves.begin(); it != OriginalLegalMoves.end(); ++it)
        {
            // handle if activity promotion
            if ((*it).activity == Activity::Promotion)
            {
                std::vector<char> promotions = {'Q', 'N', 'R', 'B'};
                for (int j = 0; j < 4; ++j)
                {
                    LegalMove lm = *it;
                    lm.promote_to = charToPieceType(promotions.at(j));
                    mylegalmoves.emplace_back(lm);
                }
            }

            // handle if activity other
            else
            {
                mylegalmoves.emplace_back(*it);
            }
        }

        // looping through legal moves
        for (auto it = mylegalmoves.begin(); it != mylegalmoves.end(); ++it)
        {
            classifyLegalMove(from, *it, b);
            // if action is Avoid Capture, Capture and Check
            if ((*it).action == Action::AvoidCaptureCaptureCheck)
            {
                numAvoidCapture_Capture_Check += 1.0;
            }

            // if action is Avoid Capture and Capture
            else if ((*it).action == Action::AvoidCaptureCapture)
            {
                numAvoidCapture_Capture += 1.0;
            }

            // if action is Avoid Capture and Check
            else if ((*it).action == Action::AvoidCaptureCheck)
            {
                numAvoidCapture_Check += 1.0;
            }

            // if action is Capture and Check
            else if ((*it).action == Action::CaptureCheck)
            {
                numCapture_Check += 1.0;
            }

            // if action is Avoid Capture ONLY
            else if ((*it).action == Action::AvoidCapture)
            {
                numAvoidCapture += 1.0;
            }

            // if action is Capture ONLY
            else if ((*it).action == Action::Capture)
            {
                numCapture += 1.0;
            }

            // if action is Avoid Capture ONLY
            else if ((*it).action == Action::Check)
            {
                numCheck += 1.0;
            }

            // if action is Neither Avoid Capture, Check or Capture
            else
            {
                numOther += 1.0;
            }
        }

        // Calculate weighting for each action type (Gotta make sure denominator not 0)
        double eachAvoidCapture_Capture_Check = (numAvoidCapture_Capture_Check > 0) ? weightAvoidCapture_Capture_Check / numAvoidCapture_Capture_Check : 0;
        double eachAvoidCapture_Capture = (numAvoidCapture_Capture > 0) ? weightAvoidCapture_Capture / numAvoidCapture_Capture : 0;
        double eachAvoidCapture_Check = (numAvoidCapture_Check > 0) ? weightAvoidCapture_Check / numAvoidCapture_Check : 0;
        double eachCapture_Check = (numCapture_Check > 0) ? weightCapture_Check / numCapture_Check : 0;
        double eachAvoidCapture = (numAvoidCapture > 0) ? weightAvoidCapture / numAvoidCapture : 0;
        double eachCapture = (numCapture > 0) ? weightCapture / numCapture : 0;
        double eachCheck = (numCheck > 0) ? weightCheck / numCheck : 0;
        double eachOther = (numOther > 0) ? weightOther / numOther : 0;

        // set up random generator
        std::random_device rd;
        std::mt19937 gen(rd());
        std::vector<double> weights;

        // put in values for the weights
        for (auto it = mylegalmoves.begin(); it != mylegalmoves.end(); ++it)
        {
            // if action is Avoid Capture, Capture and Check
            if ((*it).action == Action::AvoidCaptureCaptureCheck)
            {
                weights.emplace_back(eachAvoidCapture_Capture_Check);
            }

            // if action is Avoid Capture and Capture
            else if ((*it).action == Action::AvoidCaptureCapture)
            {
                weights.emplace_back(eachAvoidCapture_Capture);
            }

            // if action is Avoid Capture and Check
            else if ((*it).action == Action::AvoidCaptureCheck)
            {
                weights.emplace_back(eachAvoidCapture_Check);
            }

            // if action is Capture and Check
            else if ((*it).action == Action::CaptureCheck)
            {
                weights.emplace_back(eachCapture_Check);
            }

            // if action is Avoid Capture ONLY
            else if ((*it).action == Action::AvoidCapture)
            {
                weights.emplace_back(eachAvoidCapture);
            }

            // if action is Capture ONLY
            else if ((*it).action == Action::Capture)
            {
                weights.emplace_back(eachCapture);
            }

            // if action is Avoid Capture ONLY
            else if ((*it).action == Action::Check)
            {
                weights.emplace_back(eachCheck);
            }

            // if action is Neither Avoid Capture, Check or Capture
            else
            {
                weights.emplace_back(eachOther);
            }
        }

        // Create the weighted distribution
        if (mylegalmoves.size() > 0)
        {
            std::discrete_distribution<> dist(weights.begin(), weights.end());
            int randIdx = dist(gen);
            mymoves.emplace_back(from, mylegalmoves.at(randIdx));
        }
    }

    return getMoveImplHelp(mymoves);
}
