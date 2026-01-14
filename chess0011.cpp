#include <iostream>
#include <ctime>
#include <string>
using namespace std;

bool Check(int** Grid, int Turn);

void Print(int **Grid)
{
	cout << "\n\t";
	for (int i = 0; i < 8; i++)
	{
		cout << i << "\t";
	}
	cout << endl;
	for (int i = 0; i < 8; i++)
	{
		cout << i << "\t";
		for (int j = 0; j < 8; j++)
		{
			if (Grid[i][j] == 1)
				cout << "BK\t";// Black King
			else if (Grid[i][j] == 2)
				cout << "BQ\t";// Black Queen
			else if (Grid[i][j] == 3)
				cout << "BKN1\t";// Black Knight #1
			else if (Grid[i][j] == 4)
				cout << "BKN2\t";// Black Knight #2
			else if (Grid[i][j] == 5)
				cout << "BR1\t";// Black Rook #1
			else if (Grid[i][j] == 6)
				cout << "BR2\t";// Black Rook #2
			else if (Grid[i][j] == 7)
				cout << "BB1\t";// Black Bishop #1
			else if (Grid[i][j] == 8)
				cout << "BB2\t";// Black Bishop #2
			else if (Grid[i][j] == 9)
				cout << "WK\t";// White King
			else if (Grid[i][j] == 10)
				cout << "WQ\t";// White Queen
			else if (Grid[i][j] == 11)
				cout << "WKN1\t";// White Knight #1
			else if (Grid[i][j] == 12)
				cout << "WKN2\t";// White Knight #2
			else if (Grid[i][j] == 13)
				cout << "WR1\t";// White Rook #1
			else if (Grid[i][j] == 14)
				cout << "WR2\t";// White Rook #2
			else if (Grid[i][j] == 15)
				cout << "WB1\t";// White Bishop #1
			else if (Grid[i][j] == 16)
				cout << "WB2\t";// White Bishop #2
			else 
				cout << "-\t";// Empty Space
		}
		cout << endl;
	}
}

int Search(int** Grid, int Piece)
{
	int ret = -1;
	for (int i = 0; i < 8; i++)
	{
		for (int j = 0; 
		j < 8; j++)
		{
			if (Grid[i][j] == Piece)
			{
				ret = i * 10;
				ret += j;
			}
		}
	}

	return ret;
}
// Function  for KING.....
bool KingCheck(int** Grid, int Turn, int CheckMateCheck, int Piece)
{
	// Define variables for the king number, opponent's king number, start and end values for valid positions
	int KingNumber, OppKing, Start, End;
	
	// Create an array to store potiential move positions
	int* Position = new int[8];
	int index = 0;

	// Determine the king number, opponent's king number, and start/end values based on the turn and piece
	
	if (Turn == 0)//white 
	{
		KingNumber = 9;//White
		if (Piece != 0)
			KingNumber = 1;//Black
		OppKing = 1;
		// Values for Valid position
		Start = 9;
		End = 16;
	}
	else
	{
	//Black
	
		KingNumber = 1;
		if (Piece != 0)
			KingNumber = 9;
		OppKing = 9;
		Start = 1;
		End = 8;
	}

	// Find the coordinates of the king on the grid
	int Coordinates = Search(Grid, KingNumber);

	if (Coordinates == -1)
		return false;

	int Coordinates_i, Coordinates_j;
	Coordinates_j = Coordinates % 10;
	Coordinates /= 10;
	Coordinates_i = Coordinates;

	// Iterate over the neighboring cells of the king
	for (int i = Coordinates_i - 1; i <= (Coordinates_i + 1); i++)
	{
		for (int j = Coordinates_j - 1; j <= (Coordinates_j + 1); j++)
		{
			// Check if CheckMateCheck is 0
			if (CheckMateCheck == 0)
			{
				// Check if the coordinates are within the grid boundaries
				if (i > 7 || j > 7)
					break;
				
				// Check if the coordinates are valid (i.e., not outside the grid)
				if (i > -1 && i < 8 && j > -1 && j < 8)
				{
					// Check if Piece is 0 (no capture)
					if (Piece == 0)
					{
						// Check if the current grid element is the opponent's king
						if (Grid[i][j] == OppKing)
							return false; // The opponent's king is in check, invalid move
					}
					else // Piece is not 0 (capture move)
					{
						// Check if the current grid element is not empty and not the current king
						if (Grid[i][j] != 0 && Grid[i][j] != KingNumber)
						{
							// Check if the element is within the range of valid positions to store in the Position array
							if (Grid[i][j] >= Start && Grid[i][j] <= End)
							{
								cout << "\t[" << i << "," << j << "]\n";
								Position[index] = (i * 10) + j;
								index++;
							}
						}
						else if (Grid[i][j] == 0)
						{
							cout << "\t[" << i << "," << j << "]\n";
							Position[index] = (i * 10) + j;// valid positions to store in the Position array
							index++;
						}
					}
				}
			}
			else
			{
			
			// Check if the coordinates are within the grid boundaries
				if (i > 7 || j > 7)
					break;
				//cout << i << "," << j << endl;
				if (i > -1 && i<8 && j>-1 && j < 8)
				{
				// Check if the current grid element is not empty
					if (Grid[i][j] != 0)
					{
					
					// Check if the element is within the range of valid positions to store in the Position array
						if (Grid[i][j] >= Start && Grid[i][j] <= End)
						{
							// Store the current element in a temporary variable
									
									int temp = Grid[i][j];
				
										// Move the king to the current position (Grid[i][j])
											Grid[i][j] = KingNumber;
											Grid[Coordinates_i][j] = 0;
							
							// Check if the opponent's king is in check after the move
							if (Check(Grid, Turn))
							{
							// If the opponent's king is in check, undo the move and return false
								Grid[i][j] = temp;
								Grid[Coordinates_i][j] = KingNumber;
								return false;
							}
							else
							{
							// If the opponent's king is not in check, undo the move (restore original positions)
								Grid[i][j] = temp;
								Grid[Coordinates_i][j] = KingNumber;
							}
						}
					}
							// Move the king to the current position (Grid[i][Coordinates_j])
								Grid[i][Coordinates_j] = KingNumber;
								Grid[Coordinates_i][Coordinates_j] = 0;
								
								// Check if the opponent's king is in check after the move
								if (Check(Grid, Turn))
								{
									// If the opponent's king is in check, undo the move and return false
									Grid[i][Coordinates_j] = 0;
									Grid[Coordinates_i][Coordinates_j] = KingNumber;
									return false;
							}
								}
					
					else
					
					{
					// If the opponent's king is not in check, undo the move (restore original positions)
						Grid[i][Coordinates_j] = 0;
						Grid[Coordinates_i][Coordinates_j] = KingNumber;
					}
				}
			}
		}
	
// Co-ordinate   and  intial  position
	if (Piece != 0)
     {
	if (index != 0)
	{
		int temp = 0;
		int i, j;
		
		// Loop until a valid move coordinates are entered by the user
		while (temp != 1)
		{
			cout << "---------------------------------------------------------------------------------------------\n";
			cout << "Enter Coordinates of Move: \n";
			cin >> i;
			
			// Validate the entered row coordinate
			while (i < 0 || i > 7)
			{
				cout << "Enter a valid Coordinate\n";
				cin >> i;
			}
			
			cin >> j;
			
			// Validate the entered column coordinate
			while (j < 0 || j > 7)
			{
				cout << "Enter a valid Coordinate\n";
				cin >> j;
			}
			
			// Check if the entered coordinates match any valid positions in the Position array
			for (int l = 0; l < index; l++)
			{
				int temp1, temp2, temp3;
				temp1 = Position[l];
				temp2 = temp1 % 10;
				temp1 /= 10;
				temp3 = temp1;
				
				// If the entered coordinates match a valid position, set temp to 1 to exit the loop
				if (i == temp3 && j == temp2)
				{
					temp = 1;
					break;
				}
			}
		}
		
		int initial_i, initial_j, check = 0;
		
		// Loop until a valid initial position of the piece is entered by the user
		while (check != 1)
		{
			cout << "---------------------------------------------------------------------------------------------\n";
			cout << "Enter Initial Position of Piece: \n";
			cout << "Enter i: ";
			cin >> initial_i;
			
			// Validate the entered initial row position
			while (initial_i < 0 || initial_i > 7)
			{
				cout << "Please Enter i value between 0 and 7\n";
				cout << "Enter Again: ";
				cin >> initial_i;
			}
			
			cout << "Enter j: ";
			cin >> initial_j;
			
			// Validate the entered initial column position
			while (initial_j < 0 || initial_j > 7)
			{
				cout << "Please Enter j value between 0 and 7\n";
				cout << "Enter Again: ";
				cin >> initial_j;
			}
			
			// Get the coordinates of the king on the grid
			Coordinates = Search(Grid, KingNumber);
			Coordinates_j = Coordinates % 10;
				Coordinates /= 10;
				Coordinates_i = Coordinates;
				if (initial_i == Coordinates_i && Coordinates_j == initial_j)
				{
					Grid[i][j] = KingNumber;
					Grid[initial_i][initial_j] = 0;
					check = 1;
				}
			}
		}
	}

	return true;
}

bool QueenCheck(int** Grid, int Turn, int CheckMateCheck, int Piece)
{
	int QueenNumber, OppKing, TurnLimit1, TurnLimit2, Start, End;
	int* Position = new int[32];// Dynamic array to store positions
	int index = 0;
	if (Turn == 0)// Determine the values based on the turn and piece
	{
		QueenNumber = 10;// Player 1's queen number
		if (Piece != 0)
			QueenNumber = 2;// Player 2's queen number
		
		// Opponent's king number
		OppKing = 1;
		// Start index for storing positions in the Position array
		Start = 9;
		
		End = 16;// End index for storing positions in the Position array

	}
	else
	{
		QueenNumber = 2;// Player 2's queen number
		if (Piece != 0)
			QueenNumber = 10;// Player 1's queen number
		OppKing = 9;// Opponent's king number
		
		Start = 1;// Start index for storing positions in the Position array
		
		End = 8;// End index for storing positions in the Position array

	}

// Search for the queen's coordinates in the grid
	int Coordinates = Search(Grid, QueenNumber);

	if (Coordinates == -1)
		return false;

	int Coordinates_i, Coordinates_j;
	// Extract the column coordinate from the "Coordinates" variable
	Coordinates_j = Coordinates % 10;
	Coordinates /= 10;// Remove the last digit (column coordinate) from the "Coordinates" variable
	Coordinates_i = Coordinates;
	
	
	// # 01  Iterating through the rows above the Queen's position  ( upward )
	
	for (int i = Coordinates_i - 1; i > -1; i--)
	{
		if (CheckMateCheck == 0)
		{
			if (Piece == 0)// If the piece is a Queen
			{
				if (Grid[i][Coordinates_j] == OppKing)// If the opponent's King is encountered, it's not a valid move
					return false;
				if (Grid[i][Coordinates_j] != 0)// If any other piece is encountered, break the loop (the Queen can't move further in this direction)
					break;
			}
			
			 // If the piece is not a Queen
			else
			{
				if (Grid[i][Coordinates_j] != 0)// If any piece is encountered
				{
					if (Grid[i][Coordinates_j] >= Start && Grid[i][Coordinates_j] <= End)
					{
						cout << "\t[" << i << "," << Coordinates_j << "]\n";
						Position[index] = (i * 10) + Coordinates_j; // Store the position of the valid piece in the "Position" array
						index++;
					}
					
					// Break the loop (the piece can't move further in this direction)

					break;
				}
				cout << "\t[" << i << "," << Coordinates_j << "]\n";
				Position[index] = (i * 10) + Coordinates_j;
				index++;
			}
		}
		else
		{
			if (Grid[i][Coordinates_j] != 0)
			{
				if (Grid[i][Coordinates_j] >= Start && Grid[i][Coordinates_j] <= End)
				{
					int temp = Grid[i][Coordinates_j];
					Grid[i][Coordinates_j] = QueenNumber;
					Grid[Coordinates_i][Coordinates_j] = 0;
					if (Check(Grid, Turn))
					{
						Grid[i][Coordinates_j] = temp;
						Grid[Coordinates_i][Coordinates_j] = QueenNumber;
						return false;
					}
					else
					{
						Grid[i][Coordinates_j] = temp;
						Grid[Coordinates_i][Coordinates_j] = QueenNumber;
					}
				}

				break;
			}
			Grid[i][Coordinates_j] = QueenNumber;
			Grid[Coordinates_i][Coordinates_j] = 0;
			if (Check(Grid, Turn))
			{
				Grid[i][Coordinates_j] = 0;
				Grid[Coordinates_i][Coordinates_j] = QueenNumber;
				return false;
			}
			else
			{
				Grid[i][Coordinates_j] = 0;
				Grid[Coordinates_i][Coordinates_j] = QueenNumber;
			}
		}
	}
	
//  # 02 Iterate over each row, starting from Coordinates_i + 1  ( Down ward )

	for (int i = Coordinates_i + 1; i < 8; i++)
	{
	// Check if CheckMateCheck is 0
		if (CheckMateCheck == 0)
		{
		// Check if Piece is 0 (no capture)
			if (Piece == 0)
			{	
			
			// Check if the current grid element is the opponent's king
			if (Grid[i][Coordinates_j] == OppKing)
			
				return false; // The opponent's king is in the queen's path, invalid move
			
			else if (Grid[i][Coordinates_j] != 0)
			
				break; // The queen encounters another piece in its path, cannot move further in this direction
			}
			
			 // Piece is not 0 (capture move)
			else
			{
			// Check if the current grid element is not empty
				if (Grid[i][Coordinates_j] != 0)
				{
				// Check if the element is within the range of valid positions to store in the Position array
					if (Grid[i][Coordinates_j] >= Start && Grid[i][Coordinates_j] <= End)
					{
						cout << "\t[" << i << "," << Coordinates_j << "]\n";
						Position[index] = (i * 10) + Coordinates_j;
						index++;
					}
// The queen encounters another piece in its path, cannot move further in this direction
					break;
				}
				cout << "\t[" << i << "," << Coordinates_j << "]\n";
				Position[index] = (i * 10) + Coordinates_j;
				index++;
			}
		}
		else
		{
			if (Grid[i][Coordinates_j] != 0)
			{
				if (Grid[i][Coordinates_j] >= Start && Grid[i][Coordinates_j] <= End)
				{
					int temp = Grid[i][Coordinates_j];
					Grid[i][Coordinates_j] = QueenNumber;
					Grid[Coordinates_i][Coordinates_j] = 0;
					if (Check(Grid, Turn))
					{
						Grid[i][Coordinates_j] = temp;
						Grid[Coordinates_i][Coordinates_j] = QueenNumber;
						return false;
					}
					else
					{
						Grid[i][Coordinates_j] = temp;
						Grid[Coordinates_i][Coordinates_j] = QueenNumber;
					}
				}

				break;
			}
			Grid[i][Coordinates_j] = QueenNumber;
			Grid[Coordinates_i][Coordinates_j] = 0;
			if (Check(Grid, Turn))
			{
				Grid[i][Coordinates_j] = 0;
				Grid[Coordinates_i][Coordinates_j] = QueenNumber;
				return false;
			}
			else
			{
				Grid[i][Coordinates_j] = 0;
				Grid[Coordinates_i][Coordinates_j] = QueenNumber;
			}
		}
	}
// # 03 Iterating through the columns to the left of the Queen's position  ( Left side movement )

for (int j = Coordinates_j-1; j > -1; j--)
	{
		if (CheckMateCheck == 0)
		{
			if (Piece == 0) // If the piece is a Queen
			{
				if (Grid[Coordinates_i][j] == OppKing)// If the opponent's King is encountered, it's not a valid move
               
					return false;
					
				else if (Grid[Coordinates_i][j] != 0)// If any other piece is encountered, break the loop (the Queen can't move further in this direction)
					break;
			}
			else // If the piece is not a Queen
			{
				if (Grid[Coordinates_i][j] != 0)// If any piece is encountered
				{
					if (Grid[Coordinates_i][j] >= Start && Grid[Coordinates_i][j] <= End)// If the piece belongs to the valid range (Start to End)
					{
						cout << "\t[" << Coordinates_i << "," << j << "]\n";
						Position[index] = (Coordinates_i * 10) + j;// Store the position of the valid piece in the "Position" array
						index++;
					}


					break;
				}
				cout << "\t[" << Coordinates_i << "," << j << "]\n";
				Position[index] = (Coordinates_i * 10) + j;// Store the position of the empty cell in the "Position" array

				index++;
			}
		}
		else
		{
			if (Grid[Coordinates_i][j] != 0)// any other piece
			{
				if (Grid[Coordinates_i][j] >= Start && Grid[Coordinates_i][j] <= End)
				{
					int temp = Grid[Coordinates_i][j];
					Grid[Coordinates_i][j] = QueenNumber; // Move the Queen to the new position
              					
              					  Grid[Coordinates_i][Coordinates_j] = 0; // Empty the current position
             				   
             				   if (Check(Grid, Turn)) // Check if the move results in a check
					{
						Grid[Coordinates_i][j] = temp;// Undo the move
						Grid[Coordinates_i][Coordinates_j] = QueenNumber;// Restore the original position
                    
						return false;
					}
					else
					{
						Grid[Coordinates_i][j] = temp;// Undo the move
						Grid[Coordinates_i][Coordinates_j] = QueenNumber;// Restore the original position
					}
				}
// Break the loop (the piece can't move further in this direction)
				break;
			}
			Grid[Coordinates_i][j] = QueenNumber;// Move the Queen to the new position
			Grid[Coordinates_i][Coordinates_j] = 0; // Empty the current position
			if (Check(Grid, Turn))
			{
				Grid[Coordinates_i][j] = 0; // Empty the current position
				Grid[Coordinates_i][Coordinates_j] = QueenNumber;// Move the Queen to the new position
				return false;
			}
			else
			{
				Grid[Coordinates_i][j] = 0; // Empty the current position
				Grid[Coordinates_i][Coordinates_j] = QueenNumber;
			}
		}
	}

	
	// # 04 Iterating through the columns to the right of the Queen's position  ( Right  side  movement )
for (int j = Coordinates_j + 1; j < 8; j++)
{
    if (CheckMateCheck == 0)
    {
        if (Piece == 0)
        {
            if (Grid[Coordinates_i][j] == OppKing) // If the opponent's king is encountered
                return false;
            else if (Grid[Coordinates_i][j] != 0) // If any other piece is encountered
      
                break; // Break the loop (the piece can't move further in this direction)
        }
        else
        {
            if (Grid[Coordinates_i][j] != 0) // If any piece is encountered
            {
                if (Grid[Coordinates_i][j] >= Start && Grid[Coordinates_i][j] <= End) // If the piece belongs to the valid range (Start to End)
                {
                    cout << "\t[" << Coordinates_i << "," << j << "]\n";
                    Position[index] = (Coordinates_i * 10) + j; // Store the valid position in the `Position` array
                    index++;
                }

                break; // Break the loop (the piece can't move further in this direction)
            }
            cout << "\t[" << Coordinates_i << "," << j << "]\n";
      
            Position[index] = (Coordinates_i * 10) + j; // Store the empty cell position in the `Position` array
            index++;
        }
    }
    else
    {
        if (Grid[Coordinates_i][j] != 0) // If any piece is encountered
        {
            if (Grid[Coordinates_i][j] >= Start && Grid[Coordinates_i][j] <= End) // If the piece belongs to the valid range (Start to End)
            {
                int temp = Grid[Coordinates_i][j];
                Grid[Coordinates_i][j] = QueenNumber; // Move the Queen to the new position
      
                Grid[Coordinates_i][Coordinates_j] = 0; // Empty the current position
      
                if (Check(Grid, Turn)) // Check if the move results in a check
                {
                    Grid[Coordinates_i][j] = temp; // Undo the move
                    Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
                    return false;
                }
                else
                {
                    Grid[Coordinates_i][j] = temp; // Undo the move
                    Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
                }
            }

            break; // Break the loop (the piece can't move further in this direction)
        }
        Grid[Coordinates_i][j] = QueenNumber; // Move the Queen to the new position
      
        Grid[Coordinates_i][Coordinates_j] = 0; // Empty the current position
      
        if (Check(Grid, Turn)) // Check if the move results in a check
        {
            Grid[Coordinates_i][j] = 0; // Undo the move
            
            Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
            return false;
        }
        else
        {
            Grid[Coordinates_i][j] = 0; // Undo the move
            
            Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
        }
    }
}

	// # 05 Iterating diagonally to the top left of the Queen's position
for (int i = Coordinates_i - 1, j = Coordinates_j - 1; i > -1 && j > -1; i--, j--)
{
    if (CheckMateCheck == 0)
    {
        if (Piece == 0)
        {
            if (Grid[i][j] == OppKing) // If the opponent's king is encountered
                return false;
            else if (Grid[i][j] != 0) // If any other piece is encountered
                break; // Break the loop (the piece can't move further in this direction)
        }
        else
        {
            if (Grid[i][j] != 0) // If any piece is encountered
            {
                if (Grid[i][j] >= Start && Grid[i][j] <= End) // If the piece belongs to the valid range (Start to End)
                {
                    cout << "\t[" << i << "," << j << "]\n";
                    Position[index] = (i * 10) + j; // Store the valid position in the `Position` array
                    index++;
                }

                break; // Break the loop (the piece can't move further in this direction)
            }
            cout << "\t[" << i << "," << j << "]\n";
            Position[index] = (i * 10) + j; // Store the empty cell position in the `Position` array
            index++;
        }
    }
    else
    {
        if (Grid[i][j] != 0) // If any piece is encountered
        {
            if (Grid[i][j] >= Start && Grid[i][j] <= End) // If the piece belongs to the valid range (Start to End)
            {
        
                int temp = Grid[i][j];
        
                Grid[i][j] = QueenNumber; // Move the Queen to the new position
        
                Grid[Coordinates_i][Coordinates_j] = 0; // Empty the current position
                if (Check(Grid, Turn)) // Check if the move results in a check
                {
                    Grid[i][j] = temp; // Undo the move
                    Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
                    return false;
                }
                else
                {
                    Grid[i][j] = temp; // Undo the move
                    Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
                }
            }

            break; // Break the loop (the piece can't move further in this direction)
        }
        Grid[i][j] = QueenNumber; // Move the Queen to the new position
        
        Grid[Coordinates_i][Coordinates_j] = 0; // Empty the current position
        
        if (Check(Grid, Turn)) // Check if the move results in a check
        {
            Grid[i][j] = 0; // Undo the move
            Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
            return false;
        }
        else
        {
            Grid[i][j] = 0; // Undo the move
            Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
        }
    }
}
	// # 06  Iterating diagonally to the bottom left of the Queen's position
	for (int i = Coordinates_i + 1, j = Coordinates_j - 1; i < 8 && j > -1; i++, j--)
	{
	    if (CheckMateCheck == 0)
	    {
		if (Piece == 0)
		{
		    if (Grid[i][j] == OppKing) // If the opponent's king is encountered
		        return false;
		    else if (Grid[i][j] != 0) // If any other piece is encountered
		        break; // Break the loop (the piece can't move further in this direction)
		}
		else
		{
		    if (Grid[i][j] != 0) // If any piece is encountered
		    {
		        if (Grid[i][j] >= Start && Grid[i][j] <= End) // If the piece belongs to the valid range (Start to End)
		        {
		            cout << "\t[" << i << "," << j << "]\n";
		            Position[index] = (i * 10) + j; // Store the valid position in the `Position` array
		            index++;
		        }

		        break; // Break the loop (the piece can't move further in this direction)
		    }
		    cout << "\t[" << i << "," << j << "]\n";
		
		    Position[index] = (i * 10) + j; // Store the empty cell position in the `Position` array
		    index++;
		}
	    }
	    else
	    {
		if (Grid[i][j] != 0) // If any piece is encountered
		{
		    if (Grid[i][j] >= Start && Grid[i][j] <= End) // If the piece belongs to the valid range (Start to End)
		    {
		        int temp = Grid[i][j];
		        Grid[i][j] = QueenNumber; // Move the Queen to the new position
		
		        Grid[Coordinates_i][Coordinates_j] = 0; // Empty the current position
		
		        if (Check(Grid, Turn)) // Check if the move results in a check
		        {
		            Grid[i][j] = temp; // Undo the move
		            Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
		            return false;
		        }
		        else
		        {
		            Grid[i][j] = temp; // Undo the move
		            Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
		        }
		    }

		    break; // Break the loop (the piece can't move further in this direction)
		}
		Grid[i][j] = QueenNumber; // Move the Queen to the new position
		
		Grid[Coordinates_i][Coordinates_j] = 0; // Empty the current position
		
		if (Check(Grid, Turn)) // Check if the move results in a check
		{
		    Grid[i][j] = 0; // Undo the move
		    Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
		    return false;
		}
		else
		{
		    Grid[i][j] = 0; // Undo the move
		    Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
		}
	    }
     }
	// # 07 Iterating diagonally to the top right of the Queen's position
for (int i = Coordinates_i + 1, j = Coordinates_j + 1; i < 8 && j < 8; i++, j++)
{
    if (CheckMateCheck == 0)
    {
        if (Piece == 0)
        {
            if (Grid[i][j] == OppKing) // If the opponent's king is encountered
                return false;
            else if (Grid[i][j] != 0) // If any other piece is encountered
                break; // Break the loop (the piece can't move further in this direction)
        }
        else
        {
            if (Grid[i][j] != 0) // If any piece is encountered
            {
                if (Grid[i][j] >= Start && Grid[i][j] <= End) // If the piece belongs to the valid range (Start to End)
                {
                    cout << "\t[" << i << "," << j << "]\n";
                    Position[index] = (i * 10) + j; // Store the valid position in the `Position` array
                    index++;
                }

                break; // Break the loop (the piece can't move further in this direction)
            }
            cout << "\t[" << i << "," << j << "]\n";
            Position[index] = (i * 10) + j; // Store the empty cell position in the `Position` array
            index++;
        }
    }
    else
    {
        if (Grid[i][j] != 0) // If any piece is encountered
        {
            if (Grid[i][j] >= Start && Grid[i][j] <= End) // If the piece belongs to the valid range (Start to End)
            {
                int temp = Grid[i][j];
                Grid[i][j] = QueenNumber; // Move the Queen to the new position
                Grid[Coordinates_i][Coordinates_j] = 0; // Empty the current position
                if (Check(Grid, Turn)) // Check if the move results in a check
                {
                    Grid[i][j] = temp; // Undo the move
                    Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
                    return false;
                }
                else
                {
                    Grid[i][j] = temp; // Undo the move
                    Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
                }
            }

            break; // Break the loop (the piece can't move further in this direction)
        }
        Grid[i][j] = QueenNumber; // Move the Queen to the new position
        Grid[Coordinates_i][Coordinates_j] = 0; // Empty the current position
        if (Check(Grid, Turn)) // Check if the move results in a check
        {
            Grid[i][j] = 0; // Undo the move
            Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
            return false;
        }
        else
        {
            Grid[i][j] = 0; // Undo the move
            Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
        }
    }
}

	//  # 08  Iterating diagonally to the top left of the Queen's position
for (int i = Coordinates_i - 1, j = Coordinates_j + 1; i > -1 && j < 8; i--, j++)
{
    if (CheckMateCheck == 0)
    {
        if (Piece == 0)
        {
            if (Grid[i][j] == OppKing) // If the opponent's king is encountered
                return false;
            else if (Grid[i][j] != 0) // If any other piece is encountered
                break; // Break the loop (the piece can't move further in this direction)
        }
        else
        {
            if (Grid[i][j] != 0) // If any piece is encountered
            {
                if (Grid[i][j] >= Start && Grid[i][j] <= End) // If the piece belongs to the valid range (Start to End)
                {
                    cout << "\t[" << i << "," << j << "]\n";
                    Position[index] = (i * 10) + j; // Store the valid position in the `Position` array
                    index++;
                }

                break; // Break the loop (the piece can't move further in this direction)
            }
            cout << "\t[" << i << "," << j << "]\n";
            Position[index] = (i * 10) + j; // Store the empty cell position in the `Position` array
            index++;
        }
    }
    else
    {
        if (Grid[i][j] != 0) // If any piece is encountered
        {
            if (Grid[i][j] >= Start && Grid[i][j] <= End) // If the piece belongs to the valid range (Start to End)
            {
                int temp = Grid[i][j];
                Grid[i][j] = QueenNumber; // Move the Queen to the new position
                Grid[Coordinates_i][Coordinates_j] = 0; // Empty the current position
                if (Check(Grid, Turn)) // Check if the move results in a check
                {
                    Grid[i][j] = temp; // Undo the move
                    Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
                    return false;
                }
                else
                {
                    Grid[i][j] = temp; // Undo the move
                    Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
                }
            }

            break; // Break the loop (the piece can't move further in this direction)
        }
        Grid[i][j] = QueenNumber; // Move the Queen to the new position
        Grid[Coordinates_i][Coordinates_j] = 0; // Empty the current position
        if (Check(Grid, Turn)) // Check if the move results in a check
        {
            Grid[i][j] = 0; // Undo the move
            Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
            return false;
        }
        else
        {
            Grid[i][j] = 0; // Undo the move
            Grid[Coordinates_i][Coordinates_j] = QueenNumber; // Restore the original position
        }
    }
}

// Piece != 0 indicates that it is the player's turn and the Queen can move
if (Piece != 0)
{
    if (index != 0)
    {
        int temp = 0;
        int i, j;
        while (temp != 1)
        {
				cout << "---------------------------------------------------------------------------------------------\n";
				cout << "Enter Coordinates of Move: \n";
				cin >> i;
				while (i < 0 || i>7)
				{
					cout << "Enter a valid Coordinate\n";
					cin >> i;
				}
				cin >> j;
				while (j < 0 || j>7)
				{
					cout << "Enter a valid Coordinate\n";
					cin >> j;
				}
				for (int l = 0; l < index; l++)
				{
					int temp1, temp2, temp3;
					temp1 = Position[l];
					temp2 = temp1 % 10;
					temp1 /= 10;
					temp3 = temp1;
					if (i == temp3 && j == temp2)
					{
						temp = 1;
						break;
					}
				}
			}

			int initial_i, initial_j, check = 0;
			while (check != 1)
			{
				cout << "---------------------------------------------------------------------------------------------\n";
				cout << "Enter Initial Position of Piece: \n";
				cout << "Enter i: ";
				cin >> initial_i;
				while (initial_i < 0 || initial_i > 7)
				{
					cout << "Please Enter i value between 0 and 7\n";
					cout << "Enter Again: ";
					cin >> initial_i;
				}
				cout << "Enter j: ";
				cin >> initial_j;
				while (initial_j < 0 || initial_j > 7)
				{
					cout << "Please Enter j value between 0 and 7\n";
					cout << "Enter Again: ";
					cin >> initial_j;
				}
				Coordinates = Search(Grid, QueenNumber);
				Coordinates_j = Coordinates % 10;
				Coordinates /= 10;
				Coordinates_i = Coordinates;
				if (initial_i == Coordinates_i && Coordinates_j == initial_j)
				{
					Grid[i][j] = QueenNumber;
					Grid[initial_i][initial_j] = 0;
					check = 1;
				}
			}
		}
	}

	return true;
}

bool RooksCheck(int** Grid, int Turn, int CheckMateCheck, int Piece)
{
	int Rook1, OppKing, Rook2, Start, End;
	int* Position = new int[16];
	int index = 0;;
	if (Turn == 0)
	{
		Rook1 = 13;
		Rook2 = 14;
		if (Piece != 0)
		{
			Rook1 = 5;
			Rook2 = 6;
		}
		OppKing = 1;
		Start = 9;//Black
		End = 16;
	}
	else
	{
		Rook1 = 5;
		Rook2 = 6;
		if (Piece != 0)
		{
			Rook1 = 13;
			Rook2 = 14;
		}
		OppKing = 9;
		Start = 1;//White
		End = 8;
	}

	for (int i = 0; i < 2; i++)
	{
		int Coordinates, Coordinates_i, Coordinates_j;
		int PieceNum;
		if (Piece != 0)
			i++;

		if (i == 0)
		{
			Coordinates = Search(Grid, Rook1);
			PieceNum = Rook1;

			if (Coordinates == -1)
				return false;

			Coordinates_j = Coordinates % 10;
			Coordinates /= 10;
			Coordinates_i = Coordinates;
		}
		else
		{
			if (Piece != Rook2)
				Rook2 = Rook1;
			Coordinates = Search(Grid, Rook2);
			PieceNum = Rook2;

			if (Coordinates == -1)
				return false;

			Coordinates_j = Coordinates % 10;
			Coordinates /= 10;
			Coordinates_i = Coordinates;
		}

// # 01

		for (int i = Coordinates_i - 1; i > -1; i--)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[i][Coordinates_j] == OppKing)
						return false;
					if (Grid[i][Coordinates_j] != 0)
						break;
				}
				else
				{
					if (Grid[i][Coordinates_j] != 0)
					{
						if (Grid[i][Coordinates_j] >= Start && Grid[i][Coordinates_j] <= End)
						{
							cout << "\t[" << i << "," << Coordinates_j << "]\n";
							Position[index] = (i * 10) + Coordinates_j;
							index++;
						}


						break;
					}
					cout << "\t[" << i << "," << Coordinates_j << "]\n";
					Position[index] = (i * 10) + Coordinates_j;
					index++;
				}
			}
			else
			{
				if (Grid[i][Coordinates_j] != 0)
				{
					if (Grid[i][Coordinates_j] >= Start && Grid[i][Coordinates_j] <= End)
					{
						int temp = Grid[i][Coordinates_j];
						Grid[i][Coordinates_j] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[i][Coordinates_j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[i][Coordinates_j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}

					break;
				}
				Grid[i][Coordinates_j] = PieceNum;
				Grid[Coordinates_i][Coordinates_j] = 0;
				if (Check(Grid, Turn))
				{
					Grid[i][Coordinates_j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
					return false;
				}
				else
				{
					Grid[i][Coordinates_j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
				}
			}
		}
// # 02
		for (int i = Coordinates_i + 1; i < 8; i++)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[i][Coordinates_j] == OppKing)
						return false;
					else if (Grid[i][Coordinates_j] != 0)
						break;
				}
				else
				{
					if (Grid[i][Coordinates_j] != 0)
					{
						if (Grid[i][Coordinates_j] >= Start && Grid[i][Coordinates_j] <= End)
						{
							cout << "\t[" << i << "," << Coordinates_j << "]\n";
							Position[index] = (i * 10) + Coordinates_j;
							index++;
						}


						break;
					}
					cout << "\t[" << i << "," << Coordinates_j << "]\n";
					Position[index] = (i * 10) + Coordinates_j;
					index++;
				}
			}
			else
			{
				if (Grid[i][Coordinates_j] != 0)
				{
					if (Grid[i][Coordinates_j] >= Start && Grid[i][Coordinates_j] <= End)
					{
						int temp = Grid[i][Coordinates_j];
						Grid[i][Coordinates_j] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[i][Coordinates_j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[i][Coordinates_j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}

					break;
				}
				Grid[i][Coordinates_j] = PieceNum;
				Grid[Coordinates_i][Coordinates_j] = 0;
				if (Check(Grid, Turn))
				{
					Grid[i][Coordinates_j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
					return false;
				}
				else
				{
					Grid[i][Coordinates_j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
				}
			}
		}
// # 03
		for (int j = Coordinates_j - 1; j > -1; j--)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[Coordinates_i][j] == OppKing)
						return false;
					else if (Grid[Coordinates_i][j] != 0)
						break;
				}
				else
				{
					if (Grid[Coordinates_i][j] != 0)
					{
						if (Grid[Coordinates_i][j] >= Start && Grid[Coordinates_i][j] <= End)
						{
							cout << "\t[" << Coordinates_i << "," << j << "]\n";
							Position[index] = (Coordinates_i * 10) + j;
							index++;
						}


						break;
					}
					cout << "\t[" << Coordinates_i << "," << j << "]\n";
					Position[index] = (Coordinates_i * 10) + j;
					index++;
				}
			}
			else
			{
				if (Grid[Coordinates_i][j] != 0)
				{
					if (Grid[Coordinates_i][j] >= Start && Grid[Coordinates_i][j] <= End)
					{
						int temp = Grid[Coordinates_i][j];
						Grid[Coordinates_i][j] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[Coordinates_i][j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[Coordinates_i][j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}

					break;
				}
				Grid[Coordinates_i][j] = PieceNum;
				Grid[Coordinates_i][Coordinates_j] = 0;
				if (Check(Grid, Turn))
				{
					Grid[Coordinates_i][j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
					return false;
				}
				else
				{
					Grid[Coordinates_i][j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
				}
			}
		}
// # 04
		for (int j = Coordinates_j + 1; j < 8; j++)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[Coordinates_i][j] == OppKing)
						return false;
					else if (Grid[Coordinates_i][j] != 0)
						break;
				}
				else
				{
					if (Grid[Coordinates_i][j] != 0)
					{
						if (Grid[Coordinates_i][j] >= Start && Grid[Coordinates_i][j] <= End)
						{
							cout << "\t[" << Coordinates_i << "," << j << "]\n";
							Position[index] = (Coordinates_i * 10) + j;
							index++;
						}


						break;
					}
					cout << "\t[" << Coordinates_i << "," << j << "]\n";
					Position[index] = (Coordinates_i * 10) + j;
					index++;
				}
			}
			else
			{
				if (Grid[Coordinates_i][j] != 0)
				{
					if (Grid[Coordinates_i][j] >= Start && Grid[Coordinates_i][j] <= End)
					{
						int temp = Grid[Coordinates_i][j];
						Grid[Coordinates_i][j] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[Coordinates_i][j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[Coordinates_i][j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}

					break;
				}
				Grid[Coordinates_i][j] = PieceNum;
				Grid[Coordinates_i][Coordinates_j] = 0;
				if (Check(Grid, Turn))
				{
					Grid[Coordinates_i][j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
					return false;
				}
				else
				{
					Grid[Coordinates_i][j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
				}
			}
		}
	}

	if (Piece != 0)
	{
		if (index != 0)
		{
			int temp = 0;
			int i, j;
			while (temp != 1)
			{
				cout << "---------------------------------------------------------------------------------------------\n";
				cout << "Enter Coordinates of Move: \n";
				cin >> i;
				while (i < 0 || i>7)
				{
					cout << "Enter a valid Coordinate\n";
					cin >> i;
				}
				cin >> j;
				while (j < 0 || j>7)
				{
					cout << "Enter a valid Coordinate\n";
					cin >> j;
				}
				for (int l = 0; l < index; l++)
				{
					int temp1, temp2, temp3;
					temp1 = Position[l];
					temp2 = temp1 % 10;
					temp1 /= 10;
					temp3 = temp1;
					if (i == temp3 && j == temp2)
					{
						temp = 1;
						break;
					}
				}
			}

			int initial_i, initial_j, check = 0, Coordinates = 0, Coordinates_i = 0, Coordinates_j = 0;
			while (check != 1)
			{
				cout << "---------------------------------------------------------------------------------------------\n";
				cout << "Enter Initial Position of Piece: \n";
				cout << "Enter i: ";
				cin >> initial_i;
				while (initial_i < 0 || initial_i > 7)
				{
					cout << "Please Enter i value between 0 and 7\n";
					cout << "Enter Again: ";
					cin >> initial_i;
				}
				cout << "Enter j: ";
				cin >> initial_j;
				while (initial_j < 0 || initial_j > 7)
				{
					cout << "Please Enter j value between 0 and 7\n";
					cout << "Enter Again: ";
					cin >> initial_j;
				}
				Coordinates = Search(Grid, Rook2);
				Coordinates_j = Coordinates % 10;
				Coordinates /= 10;
				Coordinates_i = Coordinates;
				if (initial_i == Coordinates_i && Coordinates_j == initial_j)
				{
					Grid[i][j] = Rook2;
					Grid[initial_i][initial_j] = 0;
					check = 1;
				}
			}
		}
	}

	return true;
}

bool BishopsCheck(int** Grid, int Turn, int CheckMateCheck, int Piece)
{
	int Bishop1, OppKing, Bishop2, Start, End;
	int* Position = new int[16];
	int index = 0;
	if (Turn == 0)
	{
		Bishop1 = 15;//Black
		Bishop2 = 16;
		if (Piece != 0)
		{
			Bishop1 = 7;
			Bishop2 = 8;
		}
		OppKing = 1;
		Start = 9;
		End = 16;
	}
	else
	{
		Bishop1 = 7;
		Bishop2 = 8;//White
		if (Piece != 0)
		{
			Bishop1 = 15;
			Bishop2 = 16;
		}
		OppKing = 9;
		Start = 1;
		End = 8;
	}
	
	for (int i = 0; i < 2; i++)
	{
		int Coordinates, Coordinates_i, Coordinates_j;
		int PieceNum;
		if (Piece != 0)
			i++;

		if (i == 0)
		{
			Coordinates = Search(Grid, Bishop1);
			PieceNum = Bishop1;

			if (Coordinates == -1)
				return false;

			Coordinates_j = Coordinates % 10;
			Coordinates /= 10;
			Coordinates_i = Coordinates;
		}
		else
		{
			if (Piece != Bishop2)
				Bishop2 = Bishop1;
			Coordinates = Search(Grid, Bishop2);
			PieceNum = Bishop2;

			if (Coordinates == -1)
				return false;

			Coordinates_j = Coordinates % 10;
			Coordinates /= 10;
			Coordinates_i = Coordinates;
		}



		for (int i = Coordinates_i - 1, j = Coordinates_j - 1; i > -1 && j > -1; i--, j--)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[i][j] == OppKing)
						return false;
					else if (Grid[i][j] != 0)
						break;
				}
				else
				{
					if (Grid[i][j] != 0)
					{
						if (Grid[i][j] >= Start && Grid[i][j] <= End)
						{
							cout << "\t[" << i << "," << j << "]\n";
							Position[index] = (i * 10) + j;
							index++;
						}


						break;
					}
					cout << "\t[" << i << "," << j << "]\n";
					Position[index] = (i * 10) + j;
					index++;
				}
			}
			else
			{
				if (Grid[i][j] != 0)
				{
					if (Grid[i][j] >= Start && Grid[i][j] <= End)
					{
						int temp = Grid[i][j];
						Grid[i][j] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[i][j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[i][j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}

					break;
				}
				Grid[i][j] = PieceNum;
				Grid[Coordinates_i][Coordinates_j] = 0;
				if (Check(Grid, Turn))
				{
					Grid[i][j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
					return false;
				}
				else
				{
					Grid[i][j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
				}
			}
		}

		for (int i = Coordinates_i + 1, j = Coordinates_j - 1; i < 8 && j > -1; i++, j--)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[i][j] == OppKing)
						return false;
					else if (Grid[i][j] != 0)
						break;
				}
				else
				{
					if (Grid[i][j] != 0)
					{
						if (Grid[i][j] >= Start && Grid[i][j] <= End)
						{
							cout << "\t[" << i << "," << j << "]\n";
							Position[index] = (i * 10) + j;
							index++;
						}


						break;
					}
					cout << "\t[" << i << "," << j << "]\n";
					Position[index] = (i * 10) + j;
					index++;
				}
			}
			else
			{
				if (Grid[i][j] != 0)
				{
					if (Grid[i][j] >= Start && Grid[i][j] <= End)
					{
						int temp = Grid[i][j];
						Grid[i][j] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[i][j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[i][j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}

					break;
				}
				Grid[i][j] = PieceNum;
				Grid[Coordinates_i][Coordinates_j] = 0;
				if (Check(Grid, Turn))
				{
					Grid[i][j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
					return false;
				}
				else
				{
					Grid[i][j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
				}
			}
		}

		for (int i = Coordinates_i + 1, j = Coordinates_j + 1; i < 8 && j < 8; i++, j++)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[i][j] == OppKing)
						return false;
					else if (Grid[i][j] != 0)
						break;
				}
				else
				{
					if (Grid[i][j] != 0)
					{
						if (Grid[i][j] >= Start && Grid[i][j] <= End)
						{
							cout << "\t[" << i << "," << j << "]\n";
							Position[index] = (i * 10) + j;
							index++;
						}


						break;
					}
					cout << "\t[" << i << "," << j << "]\n";
					Position[index] = (i * 10) + j;
					index++;
				}
			}
			else
			{
				if (Grid[i][j] != 0)
				{
					if (Grid[i][j] >= Start && Grid[i][j] <= End)
					{
						int temp = Grid[i][j];
						Grid[i][j] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[i][j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[i][j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}

					break;
				}
				Grid[i][j] = PieceNum;
				Grid[Coordinates_i][Coordinates_j] = 0;
				if (Check(Grid, Turn))
				{
					Grid[i][j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
					return false;
				}
				else
				{
					Grid[i][j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
				}
			}
		}

		for (int i = Coordinates_i - 1, j = Coordinates_j + 1; i > -1 && j < 8; i--, j++)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[i][j] == OppKing)
						return false;
					else if (Grid[i][j] != 0)
						break;
				}
				else
				{
					if (Grid[i][j] != 0)
					{
						if (Grid[i][j] >= Start && Grid[i][j] <= End)
						{
							cout << "\t[" << i << "," << j << "]\n";
							Position[index] = (i * 10) + j;
							index++;
						}


						break;
					}
					cout << "\t[" << i << "," << j << "]\n";
					Position[index] = (i * 10) + j;
					index++;
				}
			}
			else
			{
				if (Grid[i][j] != 0)
				{
					if (Grid[i][j] >= Start && Grid[i][j] <= End)
					{
						int temp = Grid[i][j];
						Grid[i][j] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[i][j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[i][j] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}

					break;
				}
				Grid[i][j] = PieceNum;
				Grid[Coordinates_i][Coordinates_j] = 0;
				if (Check(Grid, Turn))
				{
					Grid[i][j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
					return false;
				}
				else
				{
					Grid[i][j] = 0;
					Grid[Coordinates_i][Coordinates_j] = PieceNum;
				}
			}
		}
	}

	if (Piece != 0)
	{
		if (index != 0)
		{
			int temp = 0;
			int i, j;
			while (temp != 1)
			{
				cout << "---------------------------------------------------------------------------------------------\n";
				cout << "Enter Coordinates of Move: \n";
				cin >> i;
				while (i < 0 || i>7)
				{
					cout << "Enter a valid Coordinate\n";
					cin >> i;
				}
				cin >> j;
				while (j < 0 || j>7)
				{
					cout << "Enter a valid Coordinate\n";
					cin >> j;
				}
				for (int l = 0; l < index; l++)
				{
					int temp1, temp2, temp3;
					temp1 = Position[l];
					temp2 = temp1 % 10;
					temp1 /= 10;
					temp3 = temp1;
					if (i == temp3 && j == temp2)
					{
						temp = 1;
						break;
					}
				}
			}

			int initial_i, initial_j, check = 0, Coordinates = 0, Coordinates_i = 0, Coordinates_j = 0;
			while (check != 1)
			{
				cout << "---------------------------------------------------------------------------------------------\n";
				cout << "Enter Initial Position of Piece: \n";
				cout << "Enter i: ";
				cin >> initial_i;
				while (initial_i < 0 || initial_i > 7)
				{
					cout << "Please Enter i value between 0 and 7\n";
					cout << "Enter Again: ";
					cin >> initial_i;
				}
				cout << "Enter j: ";
				cin >> initial_j;
				while (initial_j < 0 || initial_j > 7)
				{
					cout << "Please Enter j value between 0 and 7\n";
					cout << "Enter Again: ";
					cin >> initial_j;
				}
				Coordinates = Search(Grid, Bishop2);
				Coordinates_j = Coordinates % 10;
				Coordinates /= 10;
				Coordinates_i = Coordinates;
				if (initial_i == Coordinates_i && Coordinates_j == initial_j)
				{
					Grid[i][j] = Bishop2;
					Grid[initial_i][initial_j] = 0;
					check = 1;
				}
			}
		}
	}

	return true;
}

bool KnightsCheck(int** Grid, int Turn, int CheckMateCheck, int Piece)
{
	int Knight1, OppKing, Knight2, Start, End;
	int* Position = new int[8];
	int index = 0;
	if (Turn == 0)
	{
	//white
		Knight1 = 11;
		Knight2 = 12;
		if (Piece != 0)
		{
		//Black
			Knight1 = 3;
			Knight2 = 4;
		}
		OppKing = 1;
		Start = 9;
		End = 16;
	}
	else
	{
		Knight1 = 3;
		Knight2 = 4;
		if (Piece != 0)
		{
			Knight1 = 3;
			Knight2 = 4;
		}
		OppKing = 9;
		Start = 1;
		End = 8;
	}
	for (int i = 0; i < 2; i++)
	{
		int Coordinates, Coordinates_i, Coordinates_j;
		int PieceNum;
		if (Piece != 0)
			i++;

		if (i == 0)
		{
			Coordinates = Search(Grid, Knight1);
			PieceNum = Knight1;
			if (Coordinates == -1)
				return false;

			Coordinates_j = Coordinates % 10;
			Coordinates /= 10;
			Coordinates_i = Coordinates;
		}
		else
		{
			if (Piece != Knight2)
				Knight2 = Knight1;
			Coordinates = Search(Grid, Knight2);
			PieceNum = Knight2;

			if (Coordinates == -1)
				return false;

			Coordinates_j = Coordinates % 10;
			Coordinates /= 10;
			Coordinates_i = Coordinates;
		}

		if (Coordinates_i + 2 < 8 && Coordinates_j + 1 < 8)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[Coordinates_i + 2][Coordinates_j + 1] == OppKing)
						return false;
				}
				else
				{
					if (Grid[Coordinates_i + 2][Coordinates_j + 1] != 0)
					{
						if (Grid[Coordinates_i + 2][Coordinates_j + 1] >= Start && Grid[Coordinates_i + 2][Coordinates_j + 1] <= End)
						{
							cout << "\t[" << Coordinates_i + 2 << "," << Coordinates_j + 1 << "]\n";
							Position[index] = ((Coordinates_i + 2) * 10) + (Coordinates_j + 1);
							index++;
						}
					}
					else
					{
						cout << "\t[" << Coordinates_i + 2 << "," << Coordinates_j + 1 << "]\n";
						Position[index] = ((Coordinates_i + 2) * 10) + (Coordinates_j + 1);
						index++;
					}
				}
			}
			else
			{
			//# 08
				if (Grid[Coordinates_i + 2][Coordinates_j + 1] != 0)
				{
					if (Grid[Coordinates_i + 2][Coordinates_j + 1] >= Start && Grid[Coordinates_i + 2][Coordinates_j + 1] <= End)
					{
						int temp = Grid[Coordinates_i + 2][Coordinates_j + 1];
						Grid[Coordinates_i + 2][Coordinates_j + 1] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[Coordinates_i + 2][Coordinates_j + 1] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[Coordinates_i + 2][Coordinates_j + 1] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}
				}
				else
				{
					int temp = Grid[Coordinates_i + 2][Coordinates_j + 1];
					Grid[Coordinates_i + 2][Coordinates_j + 1] = PieceNum;
					Grid[Coordinates_i][Coordinates_j] = 0;
					if (Check(Grid, Turn))
					{
						Grid[Coordinates_i + 2][Coordinates_j + 1] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
						return false;
					}
					else
					{
						Grid[Coordinates_i + 2][Coordinates_j + 1] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
					}
				}
			}
		}

		if (Coordinates_i + 2 < 8 && Coordinates_j - 1 > -1)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[Coordinates_i + 2][Coordinates_j - 1] == OppKing)
						return false;
				}
				else
				{
					if (Grid[Coordinates_i + 2][Coordinates_j - 1] != 0)
					{
						if (Grid[Coordinates_i + 2][Coordinates_j - 1] >= Start && Grid[Coordinates_i + 2][Coordinates_j - 1] <= End)
						{
							cout << "\t[" << Coordinates_i + 2 << "," << Coordinates_j - 1 << "]\n";
							Position[index] = ((Coordinates_i + 2) * 10) + (Coordinates_j - 1);
							index++;
						}
					}
					else
					{
						cout << "\t[" << Coordinates_i + 2 << "," << Coordinates_j - 1 << "]\n";
						Position[index] = ((Coordinates_i + 2) * 10) + (Coordinates_j - 1);
						index++;
					}
				}
			}
			else
			{
			//# 02
				if (Grid[Coordinates_i + 2][Coordinates_j - 1] != 0)
				{
					if (Grid[Coordinates_i + 2][Coordinates_j - 1] >= Start && Grid[Coordinates_i + 2][Coordinates_j - 1] <= End)
					{
						int temp = Grid[Coordinates_i + 2][Coordinates_j - 1];
						Grid[Coordinates_i + 2][Coordinates_j - 1] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[Coordinates_i + 2][Coordinates_j - 1] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[Coordinates_i + 2][Coordinates_j - 1] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}
				}
				else
				{
					int temp = Grid[Coordinates_i + 2][Coordinates_j - 1];
					Grid[Coordinates_i + 2][Coordinates_j - 1] = PieceNum;
					Grid[Coordinates_i][Coordinates_j] = 0;
					if (Check(Grid, Turn))
					{
						Grid[Coordinates_i + 2][Coordinates_j - 1] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
						return false;
					}
					else
					{
						Grid[Coordinates_i + 2][Coordinates_j - 1] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
					}
				}
			}
		}

		if (Coordinates_i - 2 > -1 && Coordinates_j + 1 < 8)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[Coordinates_i - 2][Coordinates_j + 1] == OppKing)
						return false;
				}
				else
				{
					if (Grid[Coordinates_i - 2][Coordinates_j + 1] != 0)
					{
						if (Grid[Coordinates_i - 2][Coordinates_j + 1] >= Start && Grid[Coordinates_i - 2][Coordinates_j + 1] <= End)
						{
							cout << "\t[" << Coordinates_i - 2 << "," << Coordinates_j + 1 << "]\n";
							Position[index] = ((Coordinates_i - 2) * 10) + (Coordinates_j + 1);
							index++;
						}
					}
					else
					{
						cout << "\t[" << Coordinates_i - 2 << "," << Coordinates_j + 1 << "]\n";
						Position[index] = ((Coordinates_i - 2) * 10) + (Coordinates_j + 1);
						index++;
					}
				}
			}
			else
			{
			    //# 03
				if (Grid[Coordinates_i - 2][Coordinates_j + 1] != 0)
				{
					if (Grid[Coordinates_i - 2][Coordinates_j + 1] >= Start && Grid[Coordinates_i - 2][Coordinates_j + 1] <= End)
					{
						int temp = Grid[Coordinates_i - 2][Coordinates_j + 1];
						Grid[Coordinates_i - 2][Coordinates_j + 1] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[Coordinates_i - 2][Coordinates_j + 1] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[Coordinates_i - 2][Coordinates_j + 1] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}
				}
				else
				{
				
					int temp = Grid[Coordinates_i - 2][Coordinates_j + 1];
					Grid[Coordinates_i - 2][Coordinates_j + 1] = PieceNum;
					Grid[Coordinates_i][Coordinates_j] = 0;
					if (Check(Grid, Turn))
					{
						Grid[Coordinates_i - 2][Coordinates_j + 1] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
						return false;
					}
					else
					{
						Grid[Coordinates_i - 2][Coordinates_j + 1] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
					}
				}
			}
		}

		if (Coordinates_i - 2 > -1 && Coordinates_j - 1 > -1)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[Coordinates_i - 2][Coordinates_j - 1] == OppKing)
						return false;
				}
				else
				{
					if (Grid[Coordinates_i - 2][Coordinates_j - 1] != 0)
					{
						if (Grid[Coordinates_i - 2][Coordinates_j - 1] >= Start && Grid[Coordinates_i - 2][Coordinates_j - 1] <= End)
						{
							cout << "\t[" << Coordinates_i - 2 << "," << Coordinates_j - 1 << "]\n";
							Position[index] = ((Coordinates_i - 2) * 10) + (Coordinates_j - 1);
							index++;
						}
					}
					else
					{
						cout << "\t[" << Coordinates_i - 2 << "," << Coordinates_j - 1 << "]\n";
						Position[index] = ((Coordinates_i - 2) * 10) + (Coordinates_j - 1);
						index++;
					}
				}
			}
			else
			{
			//# 04
				if (Grid[Coordinates_i - 2][Coordinates_j - 1] != 0)
				{
					if (Grid[Coordinates_i - 2][Coordinates_j - 1] >= Start && Grid[Coordinates_i - 2][Coordinates_j - 1] <= End)
					{
						int temp = Grid[Coordinates_i - 2][Coordinates_j - 1];
						Grid[Coordinates_i - 2][Coordinates_j - 1] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[Coordinates_i - 2][Coordinates_j - 1] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[Coordinates_i - 2][Coordinates_j - 1] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}
				}
				else
				{
					int temp = Grid[Coordinates_i - 2][Coordinates_j - 1];
					Grid[Coordinates_i - 2][Coordinates_j - 1] = PieceNum;
					Grid[Coordinates_i][Coordinates_j] = 0;
					if (Check(Grid, Turn))
					{
						Grid[Coordinates_i - 2][Coordinates_j - 1] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
						return false;
					}
					else
					{
						Grid[Coordinates_i - 2][Coordinates_j - 1] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
					}
				}
			}
		}

		//---
		if (Coordinates_i + 1 < 8 && Coordinates_j + 2 < 8)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[Coordinates_i + 1][Coordinates_j + 2] == OppKing)
						return false;
				}
				else
				{
					if (Grid[Coordinates_i + 1][Coordinates_j + 2] != 0)
					{
						if (Grid[Coordinates_i + 1][Coordinates_j + 2] >= Start && Grid[Coordinates_i + 1][Coordinates_j + 2] <= End)
						{
							cout << "\t[" << Coordinates_i + 1 << "," << Coordinates_j + 2 << "]\n";
							Position[index] = ((Coordinates_i + 1) * 10) + (Coordinates_j + 2);
							index++;
						}
					}
					else
					{
						cout << "\t[" << Coordinates_i + 1 << "," << Coordinates_j + 2 << "]\n";
						Position[index] = ((Coordinates_i + 1) * 10) + (Coordinates_j + 2);
						index++;
					}
				}
			}
			else
			{
			//# 05
				if (Grid[Coordinates_i + 1][Coordinates_j + 2] != 0)
				{
					if (Grid[Coordinates_i + 1][Coordinates_j + 2] >= Start && Grid[Coordinates_i + 1][Coordinates_j + 2] <= End)
					{
						int temp = Grid[Coordinates_i + 1][Coordinates_j + 2];
						Grid[Coordinates_i + 1][Coordinates_j + 2] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[Coordinates_i + 1][Coordinates_j + 2] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[Coordinates_i + 1][Coordinates_j + 2] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}
				}
				else
				{
					int temp = Grid[Coordinates_i + 1][Coordinates_j + 2];
					Grid[Coordinates_i + 1][Coordinates_j + 2] = PieceNum;
					Grid[Coordinates_i][Coordinates_j] = 0;
					if (Check(Grid, Turn))
					{
						Grid[Coordinates_i + 1][Coordinates_j + 2] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
						return false;
					}
					else
					{
						Grid[Coordinates_i + 1][Coordinates_j + 2] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
					}
				}
			}
		}

		if (Coordinates_i - 1 > -1 && Coordinates_j + 2 < 8)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[Coordinates_i - 1][Coordinates_j + 2] == OppKing)
						return false;
				}
				else
				{
					if (Grid[Coordinates_i - 1][Coordinates_j + 2] != 0)
					{
						if (Grid[Coordinates_i - 1][Coordinates_j + 2] >= Start && Grid[Coordinates_i - 1][Coordinates_j + 2] <= End)
						{
							cout << "\t[" << Coordinates_i - 1 << "," << Coordinates_j + 2 << "]\n";
							Position[index] = ((Coordinates_i - 1) * 10) + (Coordinates_j + 2);
							index++;
						}
					}
					else
					{
						cout << "\t[" << Coordinates_i - 1 << "," << Coordinates_j + 2 << "]\n";
						Position[index] = ((Coordinates_i - 1) * 10) + (Coordinates_j + 2);
						index++;
					}
				}
			}
			else
			{
			//# 06
				if (Grid[Coordinates_i - 1][Coordinates_j + 2] != 0)
				{
					if (Grid[Coordinates_i - 1][Coordinates_j + 2] >= Start && Grid[Coordinates_i - 1][Coordinates_j + 2] <= End)
					{
						int temp = Grid[Coordinates_i - 1][Coordinates_j + 2];
						Grid[Coordinates_i - 1][Coordinates_j + 2] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[Coordinates_i - 1][Coordinates_j + 2] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[Coordinates_i - 1][Coordinates_j + 2] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}
				}
				else
				{
					int temp = Grid[Coordinates_i - 1][Coordinates_j + 2];
					Grid[Coordinates_i - 1][Coordinates_j + 2] = PieceNum;
					Grid[Coordinates_i][Coordinates_j] = 0;
					if (Check(Grid, Turn))
					{
						Grid[Coordinates_i - 1][Coordinates_j + 2] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
						return false;
					}
					else
					{
						Grid[Coordinates_i - 1][Coordinates_j + 2] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
					}
				}
			}
		}

		if (Coordinates_i + 1 < 8 && Coordinates_j - 2 > -1)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[Coordinates_i + 1][Coordinates_j - 2] == OppKing)
						return false;
				}
				else
				{
					if (Grid[Coordinates_i + 1][Coordinates_j - 2] != 0)
					{
						if (Grid[Coordinates_i + 1][Coordinates_j - 2] >= Start && Grid[Coordinates_i + 1][Coordinates_j - 2] <= End)
						{
							cout << "\t[" << Coordinates_i + 1 << "," << Coordinates_j - 2 << "]\n";
							Position[index] = ((Coordinates_i + 1) * 10) + (Coordinates_j - 2);
							index++;
						}
					}
					else
					{
						cout << "\t[" << Coordinates_i + 1 << "," << Coordinates_j - 2 << "]\n";
						Position[index] = ((Coordinates_i + 1) * 10) + (Coordinates_j - 2);
						index++;
					}
				}
			}
			
			
			else
			{
			//# 07
				if (Grid[Coordinates_i + 1][Coordinates_j - 2] != 0)
				{
					if (Grid[Coordinates_i + 1][Coordinates_j - 2] >= Start && Grid[Coordinates_i + 1][Coordinates_j - 2] <= End)
					{
						int temp = Grid[Coordinates_i + 1][Coordinates_j - 2];
						Grid[Coordinates_i + 1][Coordinates_j - 2] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[Coordinates_i + 1][Coordinates_j - 2] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[Coordinates_i + 1][Coordinates_j - 2] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}
				}
				else
				{
					int temp = Grid[Coordinates_i + 1][Coordinates_j - 2];
					Grid[Coordinates_i + 1][Coordinates_j - 2] = PieceNum;
					Grid[Coordinates_i][Coordinates_j] = 0;
					if (Check(Grid, Turn))
					{
						Grid[Coordinates_i + 1][Coordinates_j - 2] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
						return false;
					}
					else
					{
						Grid[Coordinates_i + 1][Coordinates_j - 2] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
					}
				}
			}
		}

		if (Coordinates_i - 1 > -1 && Coordinates_j - 2 > -1)
		{
			if (CheckMateCheck == 0)
			{
				if (Piece == 0)
				{
					if (Grid[Coordinates_i - 1][Coordinates_j - 2] == OppKing)
						return false;
				}
				else
				{
					if (Grid[Coordinates_i - 1][Coordinates_j - 2] != 0)
					{
						if (Grid[Coordinates_i - 1][Coordinates_j - 2] >= Start && Grid[Coordinates_i - 1][Coordinates_j - 2] <= End)
						{
							cout << "\t[" << Coordinates_i - 1 << "," << Coordinates_j - 2 << "]\n";
							Position[index] = ((Coordinates_i - 1) * 10) + (Coordinates_j - 2);
							index++;
						}
					}
					else
					{
						cout << "\t[" << Coordinates_i - 1 << "," << Coordinates_j - 2 << "]\n";
						Position[index] = ((Coordinates_i - 1) * 10) + (Coordinates_j - 2);
						index++;
					}
				}
			}
			
			
			else
			{
			//# 08
				if (Grid[Coordinates_i - 1][Coordinates_j - 2] != 0)
				{
					if (Grid[Coordinates_i - 1][Coordinates_j - 2] >= Start && Grid[Coordinates_i - 1][Coordinates_j - 2] <= End)
					{
						int temp = Grid[Coordinates_i - 1][Coordinates_j - 2];
						Grid[Coordinates_i - 1][Coordinates_j - 2] = PieceNum;
						Grid[Coordinates_i][Coordinates_j] = 0;
						if (Check(Grid, Turn))
						{
							Grid[Coordinates_i - 1][Coordinates_j - 2] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
							return false;
						}
						else
						{
							Grid[Coordinates_i - 1][Coordinates_j - 2] = temp;
							Grid[Coordinates_i][Coordinates_j] = PieceNum;
						}
					}
				}
				else
				{
					int temp = Grid[Coordinates_i - 1][Coordinates_j - 2];
					Grid[Coordinates_i - 1][Coordinates_j - 2] = PieceNum;
					Grid[Coordinates_i][Coordinates_j] = 0;
					if (Check(Grid, Turn))
					{
						Grid[Coordinates_i - 1][Coordinates_j - 2] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
						return false;
					}
					else
					{
						Grid[Coordinates_i - 1][Coordinates_j - 2] = temp;
						Grid[Coordinates_i][Coordinates_j] = PieceNum;
					}
				}
			}
		}
	}

	if (Piece != 0)
	{
		if (index != 0)
		{
			int temp = 0;
			int i, j;
			while (temp != 1)
			{
				cout << "---------------------------------------------------------------------------------------------\n";
				cout << "Enter Coordinates of Move: \n";
				cin >> i;
				while (i < 0 || i>7)
				{
					cout << "Enter a valid Coordinate\n";
					cin >> i;
				}
				cin >> j;
				while (j < 0 || j>7)
				{
					cout << "Enter a valid Coordinate\n";
					cin >> j;
				}
				for (int l = 0; l < index; l++)
				{
					int temp1, temp2, temp3;
					temp1 = Position[l];
					temp2 = temp1 % 10;
					temp1 /= 10;
					temp3 = temp1;
					if (i == temp3 && j == temp2)
					{
						temp = 1;
						break;
					}
				}
			}

			int initial_i, initial_j, check = 0, Coordinates = 0, Coordinates_i = 0, Coordinates_j = 0;
			while (check != 1)
			{
				cout << "---------------------------------------------------------------------------------------------\n";
				cout << "Enter Initial Position of Piece: \n";
				cout << "Enter i: ";
				cin >> initial_i;
				while (initial_i < 0 || initial_i > 7)
				{
					cout << "Please Enter i value between 0 and 7\n";
					cout << "Enter Again: ";
					cin >> initial_i;
				}
				cout << "Enter j: ";
				cin >> initial_j;
				while (initial_j < 0 || initial_j > 7)
				{
					cout << "Please Enter j value between 0 and 7\n";
					cout << "Enter Again: ";
					cin >> initial_j;
				}
				Coordinates = Search(Grid, Knight2);
				Coordinates_j = Coordinates % 10;
				Coordinates /= 10;
				Coordinates_i = Coordinates;
				if (initial_i == Coordinates_i && Coordinates_j == initial_j)
				{
					Grid[i][j] = Knight2;
					Grid[initial_i][initial_j] = 0;
					check = 1;
				}
			}
		}
	}

	return true;
}

void Initialize(int** Grid)
{
	int index_i, index_j, Count = 0;
	
	// Loop until all 16 pieces are placed on the grid
	while (Count != 16)
	{
		index_i = rand() % 7; // Generate a random row index between 0 and 6
		index_j = rand() % 7; // Generate a random column index between 0 and 6
		
		// Check if the randomly selected position is empty (0)
		if (Grid[index_i][index_j] == 0)
		{
			Grid[index_i][index_j] = Count + 1; // Place the piece (numbered from 1 to 16) on the grid
			Count++; // Increment the count of placed pieces
		}
		else
		{
			// If the randomly selected position is not empty, find the next available empty position
			while (Grid[index_i][index_j] == 0)
			{
				index_i = rand() % 8; // Generate a random row index between 0 and 7
				index_j = rand() % 8; // Generate a random column index between 0 and 7
				
				// Check if the randomly selected position is empty (0)
				if (Grid[index_i][index_j] == 0)
				{
					Grid[index_i][index_j] = Count + 1; // Place the piece (numbered from 1 to 16) on the grid
					Count++; // Increment the count of placed pieces
				}
			}
		}
	}
}

bool Check(int** Grid, int Turn)
{
	// The Check function checks if the current player is in a "check" state.
	// It calls individual check functions for each type of piece (King, Queen, Bishops, Rooks, Knights),
	// It returns true if all the individual check functions return true, indicating that the player is in check , Otherwise, it returns false.
	
	return (KingCheck(Grid, Turn, 0, 0) && QueenCheck(Grid, Turn, 0, 0) && BishopsCheck(Grid, Turn, 0, 0) && RooksCheck(Grid, Turn, 0, 0) && KnightsCheck(Grid, Turn, 0, 0));
}

bool CheckMate(int** Grid, int Turn)
{
	// The CheckMate function checks if the current player is in a "checkmate" state.
	// It first checks if the player is already in check by calling the Check function.
	// If the player is not in check, it returns false (as there is no checkmate).
	// If the player is in check, it calls individual check functions for each type of piece (Queen, Bishops, Rooks, Knights, King),
	// passing the grid, turn, checkmate check flag (1), and piece flag (0) to each function.
	// It returns true if all the individual check functions return true, indicating that the player is in checkmate ,Otherwise, it returns false.
	
	if (!Check(Grid, Turn))
	{	
		return (QueenCheck(Grid, Turn, 1, 0) && BishopsCheck(Grid, Turn, 1, 0) && RooksCheck(Grid, Turn, 1, 0) && KnightsCheck(Grid,Turn,1,0) && KingCheck(Grid,Turn,1,0));
	}

	return false;
}

void ShowMoves(int** Grid, int Turn, int Piece)
{
	if (Piece == 1 || Piece == 9)
		KingCheck(Grid, Turn, 0, Piece);
	else if (Piece == 2 || Piece == 10)
		QueenCheck(Grid, Turn, 0, Piece);
	else if (Piece == 3 || Piece == 4 || Piece == 11 || Piece == 12)
		KnightsCheck(Grid, Turn, 0, Piece);
	else if (Piece == 5 || Piece == 6 || Piece == 13 || Piece == 14)
		RooksCheck(Grid, Turn, 0, Piece);
	else if (Piece == 7 || Piece == 8 || Piece == 15 || Piece == 16)
		BishopsCheck(Grid, Turn, 0, Piece);
}

void start()
{
	int Turn = 0, select = 0, initial_i = 0, initial_j = 0, PieceSelect = 0, Checkmate = 0;
	int* piece = new int[8];
	int** Grid = new int* [8];
	for (int i = 0; i < 8; i++)
	{
		Grid[i] = new int[8];
	}

	for (int i = 0; i < 8; i++)
	{
		for (int j = 0; j < 8; j++)
		{
			Grid[i][j] = 0;
		}
	}

	Initialize(Grid);
	while (!Check(Grid, 0) || !Check(Grid, 1))//check the check mate
	{
		for (int i = 0; i < 8; i++)
		{
			for (int j = 0; j < 8; j++)
			{
				Grid[i][j] = 0;
			}
		}
		Initialize(Grid);
	}
	cout << "---------------------------------------------------------------------------------------------\n";
	cout << "\t\tWelcome to Chess Game\n";
	Print(Grid);

	while (Checkmate != 1 && Turn != 2)
	{
		cout << "---------------------------------------------------------------------------------------------\n";
		if (Turn == 0)
			cout << "Black Player's Turn\n";
		else
			cout << "White Player's Turn\n";
		cout << "Press 1 to select from King, Queen, Bishoop, Rick, Knight\n";
		cout << "Press 2 to exit\n";
		cout << "Enter: ";
		cin >> select;
		while (select < 1 || select > 2)
		{
			cout << "Please Select only from the options Provided\n";
			cout << "Enter Again: ";
			cin >> select;
		}
		if (select == 1)
		{
			int StartRange = 0;
			if (Turn == 0)
			{
				StartRange = 8;
				for (int i = 0; i < 8; i++)
				{
					piece[i] = i + 1;
				}
			}
			else
			{
				StartRange = 16;
				for (int i = 0; i < 8; i++)
				{
					piece[i] = i + 9;
				}
			}

			for (int i = 0; i < 8; i++)
			{
				for (int j = 0; j < 8; j++)
				{
					if (Grid[i][j] == piece[0])
					{
						piece[0] = 0;
					}
					else if (Grid[i][j] == piece[1])
					{
						piece[1] = 0;
					}
					if (Grid[i][j] == piece[2])
					{
						piece[2] = 0;
					}
					if (Grid[i][j] == piece[3])
					{
						piece[3] = 0;
					}
					if (Grid[i][j] == piece[4])
					{
						piece[4] = 0;
					}
					if (Grid[i][j] == piece[5])
					{
						piece[5] = 0;
					}
					if (Grid[i][j] == piece[6])
					{
						piece[6] = 0;
					}
					if (Grid[i][j] == piece[7])
					{
						piece[7] = 0;
					}
				}
			}

			cout << "Available Pieces are: \n";
			for (int i = 0; i < 8; i++)
			{
				if (Turn == 0)
				{
					if (piece[i] == 0)
					{
						if (i == 0)
							cout << "\t" << i + 1 << ") BK\n";
						else if (i == 1)
							cout << "\t" << i + 1 << ") BQ\n";
						else if (i == 2)
							cout << "\t" << i + 1 << ") BKn1\n";
						else if (i == 3)
							cout << "\t" << i + 1 << ") BKn2\n";
						else if (i == 4)
							cout << "\t" << i + 1 << ") BR1\n";
						else if (i == 5)
							cout << "\t" << i + 1 << ") BR2\n";
						else if (i == 6)
							cout << "\t" << i + 1 << ") BB1\n";
						else if (i == 7)
							cout << "\t" << i + 1 << ") BB2\n";
					}
				}
				else
				{
					if (piece[i] == 0)
					{
						if (i == 0)
							cout << "\t" << i + 9 << ") WK\n";
						else if (i == 1)
							cout << "\t" << i + 9 << ") WQ\n";
						else if (i == 2)
							cout << "\t" << i + 9 << ") WKn1\n";
						else if (i == 3)
							cout << "\t" << i + 9 << ") WKn2\n";
						else if (i == 4)
							cout << "\t" << i + 9 << ") WR1\n";
						else if (i == 5)
							cout << "\t" << i + 9 << ") WR2\n";
						else if (i == 6)
							cout << "\t" << i + 9 << ") WB1\n";
						else if (i == 7)
							cout << "\t" << i + 9 << ") WB2\n";
					}
				}
			}
			cout << "Select Piece: \n";
			cin >> PieceSelect;
			while (PieceSelect < (StartRange - 7) || PieceSelect > StartRange || Search(Grid, PieceSelect) == -1)
			{
				cout << "Select From the options provided: \n";
				cout << "Enter Again: ";
				cin >> PieceSelect;
			}
		}
		else
		{
			break;
		}
		cout << "---------------------------------------------------------------------------------------------\n";
		cout << "Available Moves are: \n";
		ShowMoves(Grid, Turn, PieceSelect);
		Print(Grid);
		if (CheckMate(Grid, Turn))
		{
			Checkmate = 1;
		}
		if (Turn == 0)
			Turn = 1;
		else
			Turn = 0;
	}

	cout << "---------------------------------------------------------------------------------------------\n";
	if (Turn == 0 && select == 1)
		cout << "Black Player Wins\n";
	else if (Turn == 1 && select == 1)
		cout << "White Player Wins\n";
	else
		cout << "Game Terminated\n";
	
}

int main()
{
	srand(time(0));
	start();
	return 0;
}
