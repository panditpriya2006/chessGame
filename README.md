[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/DM7iZNjj)
[![Open in Codespaces](https://classroom.github.com/assets/launch-codespace-2972f46106e565e64193e422d61a12cf1da4916b45550586e14ef0a7c637dd04.svg)](https://classroom.github.com/open-in-codespaces?assignment_repo_id=20049322)
# Chess Game
 
 > Authors: \<[Navya Seth](https://github.com/navya2005)\>
>  <[Melanie Rom](https://github.com/mrom002)\>
> \<[Priya Pandit](https://github.com/panditpriya2006)\>
> \<[Herbert Reyes Martinez](https://github.com/herb1m)\>



## Project Description
We chose to develop a fully functional chess game. Chess is a strategy game that has maintained its popularity for a long time, which is one of the reasons we chose this game as our project. Building it as a software project requires user-interface development and object oriented programming. This project is interesting and important to us because it allows us to implement well-defined game rules, and practice handling a complex game state. Chess also has a clear progression, making it a good program to learn the software engineering processes from.

The primary language we plan to use is C++ as the IDE we will use is VSCode. 
The libraries we will use are STL for data structures and algorithms and SFML for the graphical interface. 
Lastly, we will use GoogleTest for automated testing.

Our project will implement a traditional two-player chess game and, if time allows, we hope to implement several additional features to enhance gameplay. These include saving and loading incomplete games, allowing players to undo their moves, and potentially offering the option to play against a computer opponent. With these features, players can pause and resume matches at a later time, revisit earlier positions by reversing their last move, and enjoy single-player matches against a computer player.

The project’s input consists of player actions such as selecting and moving chess pieces, and undoing moves. The outputs are visual updates to the chessboard and pieces, reflecting moves, captures, and changes in game state like check or checkmate. The program also provides feedback for invalid moves and maintains the ability to undo previous actions by reverting to earlier game states. The use of C++ with the STL ensures efficient handling of data structures and game logic, while GoogleTest supports automated testing to maintain software quality throughout development. 

The features that the project provides is allowing players to move chess pieces, pause the game and undo moves. The player can move their piece to different spots on the board. Before confirming if they decide they want to do a different move they're able to undo the move to have their piece move back to its original place. This can be done as many times as the player wants as long as it's still their turn and they haven't confirmed their move. 

 > ## Phase II
 > In addition to completing the "User Interface Specification" and "Class Diagram" sections below, you will need to:
 > * Create an "Epic" (note) for each feature. Place these epics in the `Product Backlog` column
 > * Complete your first *sprint planning* meeting to plan out the next 7 days of work.``
 >   * Break down the "Epics" into smaller actionable user stories. Convert them into issues and assign them to team members. Place these in the `Sprint Backlog` column.
 >   * These cards should represent roughly 7 days worth of development time for your team. Then, once the sprint is over you should be repeating these steps to plan a new sprint, taking you until your second scrum meeting with the reader in phase III.
 > * Each team member needs to submit the Peer Evaluation Form on Canvas for this phase. In this form, you need to fill in the names of all team members, the percentage of work contributed by each member for phase  II, and a description of their contributions. Remember that each team member should submit the form individually.
 > * Schedule two check-ins using Calendly. Both time slots should be during your lab on week 6. Your entire team must be present for both check-ins.
 >   * The first check-in needs to be scheduled with your lab TA. During that meeting, you will discuss your project design/class diagram from phase II.
 >   * The second check-in should be scheduled with a reader. During that meeting you will discuss:
 >     * The tasks you are planning for the first sprint
 >     * How work will be divided between the team members
## User Interface Specification
 > Include a navigation diagram for your screens and the layout of each of those screens as desribed below. For all the layouts/diagrams, you can use any tool such as PowerPoint or a drawing program. (Specification requirement is adapted from the User Interface Design Document Template of CMSC 345 at the University of Maryland Global Campus)

### Navigation Diagram
<img width="730" height="513" alt="Screenshot 2025-08-14 at 10 45 18 AM" src="https://github.com/user-attachments/assets/f887fbaf-db28-4785-9b2f-39f0761f1929" />

Description: In the main menu you have the option to either load a previous game or start a new game, based on what the user clicks it'll take the user to a gameboard (either new or old). Once in the gameboard there will be a "settings" button which, when clicked, takes the user to a setting menu from which they can exit the game from or change the settings. The user can also exit the game by just clicking the "exit" button on the gameboard which will take them back to the main menu.

### Screen Layouts
Chess Board (will have a "settings" button): 
<img width="283" height="275" alt="Screenshot 2025-08-15 at 2 05 48 PM" src="https://github.com/user-attachments/assets/2db51610-2fd8-457b-993e-de3915b4fb5a" />

Main Menu: <img width="813" height="528" alt="Screenshot 2025-08-15 at 2 10 00 PM" src="https://github.com/user-attachments/assets/6358f52c-1adf-4bad-a32f-51755769f24b" />


Settings:<img width="804" height="518" alt="Screenshot 2025-08-15 at 2 11 57 PM" src="https://github.com/user-attachments/assets/4ce59fc2-1d2b-470c-9f35-4f78b20e5729" />


## Class Diagram
 > Include a **class diagram(s)** for your project and a **description** of the diagram(s). Your class diagram(s) should include all the main classes you plan for the project. This should be in sufficient detail that another group could pick up the project this point and successfully complete it. Use proper UML notation (as discussed in the course slides).

 <img width="1357" height="1029" alt="Screenshot 2025-08-21 205754" src="https://github.com/user-attachments/assets/b98e5168-7eeb-4197-9252-c88e14d8cd8d" />
 

 Description: There are currently 6 main classes that we plan to implement for our Chess game. This includes Game, Board, Square, Piece, Player, and Move. As well as other          classes, such as Pawn, Rook, etc., that will inherit from the Piece class. The Game class will be responsible for managing the game loop, players, board, and turn order. The       Board class creates the chessboard with a 2D array of 64 Squares to represent the board. The Square class represents a single square of the chessboard that may contain a Piece.    The Piece class is an abstract class that will act as a base class for every chess piece. The Player class will hold details about each player, including all the pieces they've    captured so far. And finally, the Move class will allow a piece to move from one position to another and also capture another piece. This is subject to changes and edits as we     move on with the project.

 Applied SOLID Principles:
1. Single Responsibility Principle (SRP)
How applied: Each class has a clear, single responsibility:

Game handles game flow and rules

Board manages the chess board state

Square represents individual board positions

Piece and its subclasses handle piece-specific behavior

Move encapsulates move data

Player manages player information and captured pieces

Benefit: This separation makes the code more maintainable, testable, and understandable. Changes to game rules won't affect piece movement logic, and vice versa.

2. Open/Closed Principle (OCP)
How applied: The Piece class uses a pure virtual function validMoves() that forces subclasses (Pawn, Knight, etc.) to implement their own movement logic without modifying the base class.

Benefit: You can add new piece types (like a custom chess variant piece) by extending the Piece class without changing existing code, making the system extensible.

3. Liskov Substitution Principle (LSP)
How applied: All piece subclasses inherit from Piece and implement the same interface (validMoves(), move(), etc.), ensuring they can be used interchangeably.

Benefit: The Board and Game classes can work with any Piece subclass without knowing the specific type, enabling polymorphic behavior.

Recommended Improvements:
4. Interface Segregation Principle (ISP)
Current issue: The Piece class might have too many methods. So we are planning to make seperate interfaces. Which prevents classes from being forced to implement methods they don't need.

 
 > ## Phase III
 > You will need to schedule a check-in for the second scrum meeting with the same reader you had your first scrum meeting with (using Calendly). Your entire team must be present. This meeting will occur on week 8 during lab time.
 
 > BEFORE the meeting you should do the following:
 > * Update your class diagram from Phase II to include any feedback you received from your TA/grader.
 > * Considering the SOLID design principles, reflect back on your class diagram and think about how you can use the SOLID principles to improve your design. You should then update the README.md file by adding the following:
 >   * A new class diagram incorporating your changes after considering the SOLID principles.
 >   * For each update in your class diagram, you must explain in 3-4 sentences:
 >     * What SOLID principle(s) did you apply?
 >     * How did you apply it? i.e. describe the change.
 >     * How did this change help you write better code?
 > * Perform a new sprint plan like you did in Phase II.
 > * Make sure that your README file (and Project board) are up-to-date reflecting the current status of your project and the most recent class diagram. Previous versions of the README file should still be visible through your commit history.
>  * Each team member should also submit the Peer Evaluation Form on Canvas for phase III. In this form, you need to fill in the names of all team members, the percentage of work contributed by each member for phase III, and a description of their contributions. Remember that each team member should submit the form individually.
 
> During the meeting with your reader you will discuss: 
 > * How effective your last sprint was (each member should talk about what they did)
 > * Any tasks that did not get completed last sprint, and how you took them into consideration for this sprint
 > * Any bugs you've identified and created issues for during the sprint. Do you plan on fixing them in the next sprint or are they lower priority?
 > * What tasks you are planning for this next sprint.

 
 > ## Final deliverable
 > All group members will give a demo to the reader during lab time. ou should schedule your demo on Calendly with the same reader who took your second scrum meeting. The reader will check the demo and the project GitHub repository and ask a few questions to all the team members. 
 > Before the demo, you should do the following:
 > * Complete the sections below (i.e. Screenshots, Installation/Usage, Testing)
 > * Plan one more sprint (that you will not necessarily complete before the end of the quarter). Your In-progress and In-testing columns should be empty (you are not doing more work currently) but your TODO column should have a full sprint plan in it as you have done before. This should include any known bugs (there should be some) or new features you would like to add. These should appear as issues/cards on your Project board.
 > * Make sure your README file and Project board are up-to-date reflecting the current status of your project (e.g. any changes that you have made during the project such as changes to your class diagram). Previous versions should still be visible through your commit history.
>  * Each team member should also submit the Peer Evaluation Form on Canvas for this final phase. In this form, you need to fill in the names of all team members, the percentage of work contributed by each member for the final phase, and a description of their contributions. Remember that each team member should submit the form individually.
 
 ## Screenshots
 > Screenshots of the input/output after running your application
 ## Installation/Usage
 > Instructions on installing and running your application
 ## Testing
 > How was your project tested/validated? If you used CI, you should have a "build passing" badge in this README.
 
