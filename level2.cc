#include "level2.h"
#include <random>

Level2::Level2(Colour colour, const Board &b) : CompPlayer(colour, b)
{
}

Move Level2::getMoveImplHelp(std::vector<PieceMove> &mymoves)
{
    // Intialize important variables
    double numCaptureChecks = 0.0;
    double numCaptures = 0.0;
    double numChecks = 0.0;
    double numOthers = 0.0;

    // Fill in the number of each action
    for (auto it = mymoves.begin(); it != mymoves.end(); ++it)
    {
        // if action is a capture and check
        if ((*it).lm.action == Action::CaptureCheck)
        {
            numCaptureChecks += 1.0;
        }

        // if action is a capture ONLY
        else if ((*it).lm.action == Action::Capture)
        {
            numCaptures += 1.0;
        }

        // if action is a check ONLY
        else if ((*it).lm.action == Action::Check)
        {
            numChecks += 1.0;
        }

        // if action is neither capture or check
        else
        {
            numOthers += 1.0;
        }
    }

    // Calculate weighting for each action type (Gotta make sure denominator not 0)
    double eachCaptureCheck = (numCaptureChecks > 0) ? weightCaptureCheck / numCaptureChecks : 0;
    double eachCapture = (numCaptures > 0) ? weightCapture / numCaptures : 0;
    double eachCheck = (numChecks > 0) ? weightCheck / numChecks : 0;
    double eachOther = (numOthers > 0) ? weightOther / numOthers : 0;

    // randomly generate which piece to pick
    std::random_device rd;
    std::mt19937 gen(rd());
    std::vector<double> weights;

    // Put in values for weights
    for (auto it = mymoves.begin(); it != mymoves.end(); ++it)
    {
        // if action is a capture and check
        if ((*it).lm.action == Action::CaptureCheck)
        {
            weights.emplace_back(eachCaptureCheck);
        }

        // if action is a capture ONLY
        else if ((*it).lm.action == Action::Capture)
        {
            weights.emplace_back(eachCapture);
        }

        // if action is a check ONLY
        else if ((*it).lm.action == Action::Check)
        {
            weights.emplace_back(eachCheck);
        }

        // if action is neither capture or check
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

Move Level2::getMoveImpl(const Board &b)
{
    // Initialize local variables
    int numPieces = pieces.size();
    std::vector<PieceMove> mymoves;

    // Find number of captures and checks, captures, checks
    for (int i = 0; i < numPieces; ++i)
    {
        // Initializing in loop variables
        double numCaptureChecks = 0.0;
        double numCaptures = 0.0;
        double numChecks = 0.0;
        double numOthers = 0.0;

        // Intializing from and mylegalmoves
        Position from = positions.at(i);
        auto OrginialLegalMoves = pieces[i]->getLegalMoves(from, b);
        std::vector<LegalMove> mylegalmoves;

        // for each promotion legal move, make each promote type, into its own legal move
        for (auto it = OrginialLegalMoves.begin(); it != OrginialLegalMoves.end(); ++it)
        {
            // handle activity promotion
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

            // handle activity others
            else
            {
                mylegalmoves.emplace_back(*it);
            }
        }

        // classify each legal move, and find the number of each action category
        for (auto it = mylegalmoves.begin(); it != mylegalmoves.end(); ++it)
        {
            classifyLegalMove(from, *it, b);
            // if action is a capture and check
            if ((*it).action == Action::CaptureCheck)
            {
                numCaptureChecks += 1.0;
            }

            // if action is a capture ONLY
            else if ((*it).action == Action::Capture)
            {
                numCaptures += 1.0;
            }

            // if action is a check ONLY
            else if ((*it).action == Action::Check)
            {
                numChecks += 1.0;
            }

            // if action is neither capture or check
            else
            {
                numOthers += 1.0;
            }
        }

        // Calculate weighting for each action type (Gotta make sure denominator not 0)
        double eachCaptureCheck = (numCaptureChecks > 0) ? weightCaptureCheck / numCaptureChecks : 0;
        double eachCapture = (numCaptures > 0) ? weightCapture / numCaptures : 0;
        double eachCheck = (numChecks > 0) ? weightCheck / numChecks : 0;
        double eachOther = (numOthers > 0) ? weightOther / numOthers : 0;

        // set up random generator
        std::random_device rd;
        std::mt19937 gen(rd());
        std::vector<double> weights;

        // Put in values for weights
        for (auto it = mylegalmoves.begin(); it != mylegalmoves.end(); ++it)
        {
            // if action is a capture and check
            if ((*it).action == Action::CaptureCheck)
            {
                weights.emplace_back(eachCaptureCheck);
            }

            // if action is a capture ONLY
            else if ((*it).action == Action::Capture)
            {
                weights.emplace_back(eachCapture);
            }

            // if action is a check ONLY
            else if ((*it).action == Action::Check)
            {
                weights.emplace_back(eachCheck);
            }

            // if action is neither capture or check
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

    // Find which move in mymoves to pick
    return getMoveImplHelp(mymoves);
}
