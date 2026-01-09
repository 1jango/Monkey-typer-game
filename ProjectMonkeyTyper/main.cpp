#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include "SFML/Audio.hpp"

enum GameState {
    MAIN_MENU, GAME, HIGH_SCORES, CONFIRM_EXIT
};

struct Button {
    sf::RectangleShape shape;
    sf::Text text;
};

struct MovingWord {
    std::string word;
    sf::Text text;
    float speed;
};

auto centerOrigin(sf::Text &text) {
    sf::FloatRect bounds = text.getGlobalBounds();
    text.setOrigin(bounds.width / 2, bounds.height / 2);
}

auto createButton(Button &button, const sf::Font &font, const std::string &textString, float posX, float posY) {
    button.shape.setSize(sf::Vector2f(200, 50));
    button.shape.setFillColor(sf::Color::Blue);
    button.shape.setPosition(posX, posY);

    button.text.setFont(font);
    button.text.setString(textString);
    button.text.setCharacterSize(24);
    button.text.setFillColor(sf::Color::Yellow);

    float textPosX = posX + button.shape.getSize().x/2;
    float textPosY = posY + button.shape.getSize().y / 2;

    button.text.setPosition(textPosX, textPosY);
    centerOrigin(button.text);
}

std::string get_new_word(const std::vector<std::string> &words, std::unordered_set<int> &used_words) {
    if (used_words.size() >= words.size()) {
        used_words.clear();
    }
    int random_index;
    std::string new_word;

    do {
        random_index = std::rand() % words.size();
        new_word = words[random_index];
    } while (used_words.find(random_index) != used_words.end());

    used_words.insert(random_index);
    return new_word;
}

auto resetGame(int &score, int &lives, std::vector<MovingWord> &movingWords, sf::Clock &game_clock,
               const std::vector<std::string> &words, std::unordered_set<int> &used_words,
               const std::vector<sf::Font> &fonts, std::unordered_map<std::string, int> &fontSizes,
               sf::Text &timerText, sf::Text &scoreText, bool &gameOver, bool &isTimerRunning,
               std::vector<int> &high_scores,
               std::vector<sf::Sprite> &hearts, const sf::Texture &heart_texture, sf::Music &backGroundMusic) {

    if (score > 0) {
        high_scores.push_back(score);
        std::sort(high_scores.begin(), high_scores.end(), std::greater<int>());
    }

    score = 0;
    lives = 4;
    game_clock.restart();
    used_words.clear();
    gameOver = false;
    isTimerRunning = true;
    backGroundMusic.play();



    movingWords.clear();
    for (int i = 0; i < 5; ++i) {
        MovingWord mw;
        mw.word = get_new_word(words, used_words);
        mw.text.setString(mw.word);
        mw.text.setFillColor(sf::Color::Yellow);

        int random_font_index = std::rand() % fonts.size();
        const sf::Font &selectedFont = fonts[random_font_index];
        mw.text.setFont(selectedFont);
        mw.text.setCharacterSize(fontSizes[selectedFont.getInfo().family]);
        mw.text.setPosition(0, 50 + i * 100);

        mw.speed = 50.0f + std::rand() % 51;
        movingWords.push_back(mw);
    }

    timerText.setString("Time left: 60");
    scoreText.setString("Score: 0");

    hearts.clear();
    for (int i = 0; i < lives; ++i) {
        sf::Sprite heart;
        heart.setTexture(heart_texture);
        heart.setScale(0.1f, 0.1f);
        heart.setPosition(10 + i * 40, 550);
        hearts.push_back(heart);
    }
}


void addNewWord(std::vector<MovingWord> &movingWords, const std::vector<std::string> &words,
                std::unordered_set<int> &used_words, const std::vector<sf::Font> &fonts,
                const std::unordered_map<std::string, int> &fontSizes) {
    MovingWord mw;
    mw.word = get_new_word(words, used_words);
    mw.text.setString(mw.word);
    mw.text.setFillColor(sf::Color::Yellow);
    int random_font_index = std::rand() % fonts.size();
    const sf::Font &selectedFont = fonts[random_font_index];
    mw.text.setFont(selectedFont);
    mw.text.setCharacterSize(fontSizes.at(selectedFont.getInfo().family));
    mw.text.setPosition(0, 50 + (std::rand() % 5) * 100);
    mw.speed = 50.0f + std::rand() % 51;
    movingWords.push_back(mw);
}

auto main() -> int {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Monkey Typer");
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    std::vector<sf::Font> fonts;
    std::unordered_map<std::string, int> fontSizes;

    sf::Font font;
    if (!font.loadFromFile("D:/CLion 2023.3.4/ProjectMonkeyTyper/fonts/RedditMono-VariableFont_wght.ttf")) {
        std::cerr << "Error loading redditMono font" << std::endl;
    } else {
        fonts.push_back(font);
        fontSizes["Reddit Mono"] = 25;
    }

    sf::Font pixelFont;
    if (!pixelFont.loadFromFile("D:/Clion 2023.3.4/ProjectMonkeyTyper/fonts/pixel.ttf")) {
        std::cerr << "Problem z zaladowaniem czcionki pixel" << std::endl;
    } else {
        fonts.push_back(pixelFont);
        fontSizes["Pixeboy"] = 25;
    }

    sf::Font back;
    if (!back.loadFromFile("D:/Clion 2023.3.4/ProjectMonkeyTyper/fonts/BACKTO1982.TTF")) {
        std::cerr << "Error loading font back to 1982" << std::endl;
    } else {
        fonts.push_back(back);
        fontSizes["Back to 1982"] = 20;
    }

    sf::Font arcade;
    if (!arcade.loadFromFile("D:/Clion 2023.3.4/ProjectMonkeyTyper/fonts/ARCADE.TTF")) {
        std::cerr << "Error loading font arcade" << std::endl;
    } else {
        fonts.push_back(arcade);
        fontSizes["Arcade"] = 30;
    }

    sf::Font arcadeClassic;
    if (!arcadeClassic.loadFromFile("D:/Clion 2023.3.4/ProjectMonkeyTyper/fonts/ARCADECLASSIC.TTF")) {
        std::cerr << "Error loading font arcade classic" << std::endl;
    } else {
        fonts.push_back(arcadeClassic);
        fontSizes["ArcadeClassic"] = 30;
    }

    sf::Font font3x5;
    if (!font3x5.loadFromFile("D:/Clion 2023.3.4/ProjectMonkeyTyper/fonts/3x5.ttf")) {
        std::cerr << "Error loading 3x5 font " << std::endl;
    } else {
        fonts.push_back(font3x5);
        fontSizes["3x5"] = 20;
    }

    sf::Texture heart_texture;
    if (!heart_texture.loadFromFile("D:/Clion 2023.3.4/ProjectMonkeyTyper/backgrounds/hp.png")) {
        std::cerr << "Error loading heart texture" << std::endl;
        return -1;
    }

    std::vector<std::string> words = {
            "apple", "banana", "cherry", "date", "elderberry",
            "fig", "grape", "honeydew", "kiwi", "lemon",
            "mango", "nectarine", "orange", "papaya", "quince",
            "raspberry", "strawberry", "tangerine", "ugli", "voavanga",
            "watermelon", "xigua", "yellowfruit", "zucchini",
            "apricot", "blackberry", "blueberry", "cantaloupe", "clementine",
            "dragonfruit", "gooseberry", "grapefruit", "jackfruit", "kumquat",
            "lime", "lychee", "mandarin", "mulberry", "nectar",
            "olive", "peach", "pear", "persimmon", "pineapple",
            "plum", "pomegranate", "pumpkin", "rhubarb", "starfruit",
            "tomato", "watercress", "yam", "zest", "coconut",
            "elderflower", "fruit", "grapeseed", "hazelnut", "jujube",
            "kiwifruit", "loquat", "mangosteen", "nectarine", "olive",
            "peapod", "quince", "redcurrant", "soursop", "tamarind"
    };

    auto high_scores = std::vector<int>();
    std::unordered_set<int> used_words;
    std::vector<MovingWord> movingWords;

    sf::Text userInputText;
    userInputText.setFont(font);
    userInputText.setCharacterSize(25);
    userInputText.setFillColor(sf::Color::White);
    userInputText.setPosition(300, 10);

    std::string user_input;

    const int game_duration = 120;
    sf::Clock gameClock;

    sf::Text timerText;
    timerText.setFont(pixelFont);
    timerText.setCharacterSize(30);
    timerText.setFillColor(sf::Color::Yellow);
    timerText.setPosition(10, 10);

    int score = 0;
    int lives = 4;

    sf::Text scoreText;
    scoreText.setFont(pixelFont);
    scoreText.setCharacterSize(30);
    scoreText.setFillColor(sf::Color::Yellow);
    scoreText.setPosition(600, 5);

    sf::Text finalScoreText;
    finalScoreText.setFont(pixelFont);
    finalScoreText.setCharacterSize(30);
    finalScoreText.setFillColor(sf::Color::Red);
    finalScoreText.setPosition(300, 60);
    finalScoreText.setString("GAME OVER");

    bool gameOver = false;

    bool isTimerRunning = true;

    bool screen_flash_red = false;
    sf::Clock flashClock;

    std::vector<sf::Sprite> hearts;

    GameState game_state = MAIN_MENU;

    Button start_button;
    createButton(start_button, pixelFont, "Start Game", 300, 200);

    Button scores_button;
    createButton(scores_button, pixelFont, "High Scores", 300, 300);

    Button exit_button;
    createButton(exit_button, pixelFont, "Exit", 300, 400);

    Button yes_button;
    createButton(yes_button, pixelFont, "Yes", 150, 300);

    Button no_button;
    createButton(no_button, pixelFont, "No", 450, 300);

    Button back_to_main_menu_button;
    createButton(back_to_main_menu_button, pixelFont, "Main Menu", 300, 500);
    back_to_main_menu_button.shape.setSize(sf::Vector2f(200, 50));

    sf::Text confirm_exit_text;
    confirm_exit_text.setFont(pixelFont);
    confirm_exit_text.setString("Are you sure you want to exit?");
    confirm_exit_text.setCharacterSize(30);
    confirm_exit_text.setFillColor(sf::Color::White);
    confirm_exit_text.setPosition(400, 200);
    centerOrigin(confirm_exit_text);

    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile("D:/CLion 2023.3.4/ProjectMonkeyTyper/sounds/coin.wav")) {
        std::cerr << "Error loading coin sound" << std::endl;
    }
    sf::Sound cWord;
    cWord.setBuffer(buffer);

    sf::SoundBuffer buffer1;
    if (!buffer1.loadFromFile("D:/CLion 2023.3.4/ProjectMonkeyTyper/sounds/gameOver.wav")) {
        std::cerr << "Error loading game over sound" << std::endl;
    }
    sf::Sound gameOver_sound;
    gameOver_sound.setBuffer(buffer1);

    sf::SoundBuffer sb;
    if (!sb.loadFromFile("D:/Clion 2023.3.4/ProjectMonkeyTyper/sounds/iWord.wav")) {
        std::cerr << "Error loading incorrect word sound" << std::endl;
    }
    sf::Sound iWord;
    iWord.setBuffer(sb);

    sf::SoundBuffer bs;
    if (!bs.loadFromFile("D:/Clion 2023.3.4/ProjectMonkeyTyper/sounds/buttonClick.ogg")) {
        std::cerr << "Error loading button sound" << std::endl;
    }
    sf::Sound buttonSound;
    buttonSound.setBuffer(bs);

    sf::Clock frameClock;


    sf::Music backgroundMusic;

    if (!backgroundMusic.openFromFile("D:/Clion 2023.3.4/ProjectMonkeyTyper/sounds/backgroundMusic.mp3")) {
        std::cerr << "Failed to load backgruond music" << std::endl;
    }
    backgroundMusic.setLoop(true);


    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (game_state == MAIN_MENU) {
                if (event.type == sf::Event::MouseButtonPressed) {
                    if (start_button.shape.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                        buttonSound.play();
                        game_state = GAME;
                        backgroundMusic.play();
                        resetGame(score, lives, movingWords, gameClock, words, used_words, fonts, fontSizes, timerText,
                                  scoreText, gameOver, isTimerRunning, high_scores, hearts, heart_texture,backgroundMusic);
                    } else if (scores_button.shape.getGlobalBounds().contains(event.mouseButton.x,
                                                                              event.mouseButton.y)) {

                        game_state = HIGH_SCORES;
                        buttonSound.play();
                    } else if (exit_button.shape.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                        buttonSound.play();
                        game_state = CONFIRM_EXIT;
                    }
                }
            } else if (game_state == GAME) {

                if (event.type == sf::Event::MouseButtonPressed) {
                    if (back_to_main_menu_button.shape.getGlobalBounds().contains(event.mouseButton.x,
                                                                                  event.mouseButton.y)) {
                        buttonSound.play();
                        game_state = MAIN_MENU;
                        backgroundMusic.stop();
                    }
                }


                if (event.type == sf::Event::TextEntered && !gameOver) {
                    if (event.text.unicode == '\b' && !user_input.empty()) {
                        user_input.pop_back();
                        userInputText.setString(user_input);
                    } else if (event.text.unicode < 128 && event.text.unicode != '\b') {
                        char entered_char = static_cast<char>(event.text.unicode);
                        if (entered_char == '\r' || entered_char == '\n') {
                            user_input.erase(std::remove(user_input.begin(), user_input.end(), '\r'), user_input.end());
                            user_input.erase(std::remove(user_input.begin(), user_input.end(), '\n'), user_input.end());
                            bool word_found = false;
                            for (auto it = movingWords.begin(); it != movingWords.end();) {
                                if (user_input == it->word) {
                                    score++;
                                    cWord.play();
                                    user_input.clear();
                                    userInputText.setString(user_input);
                                    scoreText.setFillColor(sf::Color::Green);
                                    flashClock.restart();
                                    it = movingWords.erase(it);
                                    word_found = true;
                                    addNewWord(movingWords, words, used_words, fonts, fontSizes);
                                } else {
                                    ++it;
                                }
                            }
                            if (!word_found) {
                                iWord.play();
                                user_input.clear();
                                userInputText.setString(user_input);
                                screen_flash_red = true;
                                flashClock.restart();
                                if (--lives <= 0) {
                                    gameOver = true;
                                    gameOver_sound.play();
                                    finalScoreText.setString("Game Over\nPress Mouse1 to restart");
                                } else {
                                    hearts.pop_back();
                                }
                            }
                        } else {
                            user_input += entered_char;
                            userInputText.setString(user_input);
                        }
                    }
                }
                if (event.type == sf::Event::MouseButtonPressed && gameOver) {
                    gameOver = false;
                    resetGame(score, lives, movingWords, gameClock, words, used_words, fonts, fontSizes, timerText,
                              scoreText, gameOver, isTimerRunning, high_scores, hearts, heart_texture,backgroundMusic);
                }
            } else if (game_state == HIGH_SCORES) {
                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Escape) {
                        game_state = MAIN_MENU;
                    }
                }
            } else if (game_state == CONFIRM_EXIT) {
                if (event.type == sf::Event::MouseButtonPressed) {
                    if (yes_button.shape.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                        buttonSound.play();
                        window.close();
                    } else if (no_button.shape.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                        buttonSound.play();
                        game_state = MAIN_MENU;
                    }
                }
            }
        }

        if (flashClock.getElapsedTime() >= sf::seconds(0.2f)) {
            scoreText.setFillColor(sf::Color::Yellow);
        }

        if (screen_flash_red && flashClock.getElapsedTime() >= sf::seconds(0.2f)) {
            screen_flash_red = false;
        }

        if (screen_flash_red) {
            window.clear(sf::Color::Red);
        } else {
            window.clear(sf::Color::Black);
        }

        if (game_state == GAME) {

           if (isTimerRunning) {
                int elapsedTime = static_cast<int>(gameClock.getElapsedTime().asSeconds());
                int remainingTime = game_duration - elapsedTime;
                if (remainingTime < 0) {
                    remainingTime = 0;
                }

                std::stringstream sTime;
                sTime << "Time left: " << remainingTime << "s";
                timerText.setString(sTime.str());

                std::stringstream sScore;
                sScore << "Score: " << score;
                scoreText.setString(sScore.str());

                if (remainingTime == 0 && !gameOver) {
                    backgroundMusic.stop();
                    gameOver = true;
                    finalScoreText.setString("Game Over\nPress Mouse1 to restart");
                    isTimerRunning = false;
                }
            }

            float deltaTime = frameClock.restart().asSeconds();
            for (auto it = movingWords.begin(); it != movingWords.end();) {
                it->text.move(it->speed * deltaTime / 3, 0);
                window.draw(it->text);
                if (it->text.getPosition().x > window.getSize().x) {
                        iWord.play();
                    it = movingWords.erase(it);
                    if (--lives <= 0) {
                        gameOver = true;
                        gameOver_sound.play();
                        finalScoreText.setString("Game Over\nPress Mouse1 to restart");
                    } else {
                        hearts.pop_back();
                        addNewWord(movingWords, words, used_words, fonts, fontSizes);
                    }
                } else {
                    ++it;
                }
            }

            window.draw(userInputText);
            window.draw(timerText);
            window.draw(scoreText);
            window.draw(back_to_main_menu_button.shape);
            window.draw(back_to_main_menu_button.text);

            if (!gameOver) {
                for (const auto &heart: hearts) {
                    window.draw(heart);
                }
            } else {
                window.draw(finalScoreText);
            }
        } else if (game_state == MAIN_MENU) {
            window.draw(start_button.shape);
            window.draw(start_button.text);
            window.draw(scores_button.shape);
            window.draw(scores_button.text);
            window.draw(exit_button.shape);
            window.draw(exit_button.text);
        } else if (game_state == HIGH_SCORES) {
            sf::Text high_scores_text;
            high_scores_text.setFont(pixelFont);
            high_scores_text.setString("High Scores (Press ESC to return)");
            high_scores_text.setCharacterSize(30);
            high_scores_text.setFillColor(sf::Color::White);
            high_scores_text.setPosition(200, 200);
            window.draw(high_scores_text);

            for (size_t i = 0; i < high_scores.size(); ++i) {
                sf::Text score_text;
                score_text.setFont(pixelFont);
                score_text.setCharacterSize(24);
                score_text.setFillColor(sf::Color::White);
                score_text.setPosition(200, 250 + i * 30);
                score_text.setString(std::to_string(i + 1) + ". Score: " + std::to_string(high_scores[i]));
                window.draw(score_text);
            }
        } else if (game_state == CONFIRM_EXIT) {
            window.draw(confirm_exit_text);
            window.draw(yes_button.shape);
            window.draw(yes_button.text);
            window.draw(no_button.shape);
            window.draw(no_button.text);
        }

        window.display();
    }

    return 0;
}
