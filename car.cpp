#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <sstream>

using namespace sf;
using namespace std;

enum GameState { MENU, PLAYING, PAUSED, GAMEOVER };

// ---------------- PLAYER ---------------- //
class PlayerCar {
private:
    Sprite sprite;
    static Texture texture;

public:
    PlayerCar(float x, float y) {
        texture.loadFromFile("Assets/WhiteCar.png");
        sprite.setTexture(texture);
        sprite.setScale(0.5f, 0.5f);
        sprite.setPosition(x, y);
    }

    void handleInput(float dt) {
        float speed = 250;

        if (Keyboard::isKeyPressed(Keyboard::Left))
            sprite.move(-speed * dt, 0);

        if (Keyboard::isKeyPressed(Keyboard::Right))
            sprite.move(speed * dt, 0);

        if (sprite.getPosition().x < 0)
            sprite.setPosition(0, sprite.getPosition().y);

        if (sprite.getPosition().x > 220)
            sprite.setPosition(220, sprite.getPosition().y);
    }

    FloatRect getBounds() { return sprite.getGlobalBounds(); }
    void draw(RenderWindow &window) { window.draw(sprite); }
};
Texture PlayerCar::texture;

// ---------------- ENEMY ---------------- //
class EnemyCar {
private:
    Sprite sprite;
    static vector<Texture> textures;
    static bool loaded;

public:
    EnemyCar(float x, float y) {
        if (!loaded) {
            vector<string> files = {
                "Assets/RedCar1.png",
                "Assets/RedCar2.png",
                "Assets/YellowCar1.png",
                "Assets/YellowCar2.png",
                "Assets/YellowCar3.png"
            };

            for (auto &f : files) {
                Texture tex;
                tex.loadFromFile(f);
                textures.push_back(tex);
            }
            loaded = true;
        }

        sprite.setTexture(textures[rand() % textures.size()]);
        sprite.setScale(0.5f, 0.5f);
        sprite.setPosition(x, y);
    }

    void update(float speed, float dt) {
        sprite.move(0, speed * dt);
    }

    FloatRect getBounds() { return sprite.getGlobalBounds(); }
    Vector2f getPosition() { return sprite.getPosition(); }
    void setPosition(float x, float y) { sprite.setPosition(x, y); }
    void draw(RenderWindow &window) { window.draw(sprite); }
};
vector<Texture> EnemyCar::textures;
bool EnemyCar::loaded = false;

// ---------------- MAIN ---------------- //
int main() {
    RenderWindow window(VideoMode(300, 600), "Car Dodging Game");

    // Sounds
    SoundBuffer startBuffer, crashBuffer, runBuffer;
    startBuffer.loadFromFile("Assets/car_start.wav");
    crashBuffer.loadFromFile("Assets/car_crash.wav");
    runBuffer.loadFromFile("Assets/car_run.wav");

    Sound startSound, crashSound, runSound;
    startSound.setBuffer(startBuffer);
    crashSound.setBuffer(crashBuffer);
    runSound.setBuffer(runBuffer);
    runSound.setLoop(true);

    // Divider
    RectangleShape divider[11];
    for (int i = 0; i < 11; i++) {
        divider[i].setSize(Vector2f(10, 50));
        divider[i].setFillColor(Color::White);
        divider[i].setPosition(145, -60 + i * 60);
    }

    float dividerSpeed = 200;

    PlayerCar player(120, 500);
    vector<EnemyCar> enemies;

    float enemySpeed = 80; // slower start
    Clock clock;

    int score = 0, gameSpeed = 1;

    // FONT
    Font font;
    font.loadFromFile("Assets/KOMIKAP_.ttf");

    Text text;
    text.setFont(font);
    text.setCharacterSize(20);
    text.setPosition(20, 200);

    Text scoreText, speedText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(16);
    scoreText.setPosition(10, 10);

    speedText.setFont(font);
    speedText.setCharacterSize(16);
    speedText.setPosition(180, 10);

    GameState state = MENU;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::KeyPressed) {
                if (event.key.code == Keyboard::Escape)
                    window.close();

                if (state == MENU && event.key.code == Keyboard::Enter) {
                    state = PLAYING;
                    startSound.play();
                    runSound.play();

                    enemies.clear();

                    // 🔥 REDUCED ENEMY COUNT + BETTER SPACING
                    for (int i = 0; i < 3; i++)
                        enemies.push_back(EnemyCar(rand() % 230, -250 * i));
                }

                else if (state == PLAYING && event.key.code == Keyboard::Enter) {
                    state = PAUSED;
                    runSound.pause();
                }

                else if (state == PAUSED && event.key.code == Keyboard::Enter) {
                    state = PLAYING;
                    runSound.play();
                }

                else if (state == GAMEOVER && event.key.code == Keyboard::Enter) {
                    state = MENU;
                    score = 0;
                    gameSpeed = 1;
                    enemySpeed = 80;
                }
            }
        }

        // ---------------- GAME LOGIC ---------------- //
        if (state == PLAYING) {
            player.handleInput(dt);

            for (auto &e : enemies) {
                e.update(enemySpeed, dt);

                if (e.getPosition().y > 600) {
                    score++;
                    e = EnemyCar(rand() % 230, -150);

                    // 🔥 SLOWER DIFFICULTY INCREASE
                    if (score % 20 == 0) {
                        gameSpeed++;
                        enemySpeed += 10;
                    }
                }

                if (e.getBounds().intersects(player.getBounds())) {
                    state = GAMEOVER;
                    runSound.stop();
                    crashSound.play();
                }
            }

            for (int i = 0; i < 11; i++) {
                float y = divider[i].getPosition().y;
                y += dividerSpeed * dt;
                if (y > 600) y = -60;
                divider[i].setPosition(145, y);
            }
        }

        // ---------------- DRAW ---------------- //
        window.clear(Color::Black);

        if (state == MENU) {
            text.setString(
                "CAR DODGING GAME\n\n"
                "ENTER - Start\n"
                "ESC - Exit\n\n"
                "Controls:\n"
                "Left/Right - Move\n"
                "ENTER - Pause"
            );
            window.draw(text);
        }
        else {
            for (int i = 0; i < 11; i++)
                window.draw(divider[i]);

            player.draw(window);

            for (auto &e : enemies)
                e.draw(window);

            stringstream ss, sp;
            ss << "Score: " << score;
            sp << "Speed: " << gameSpeed;

            scoreText.setString(ss.str());
            speedText.setString(sp.str());

            window.draw(scoreText);
            window.draw(speedText);

            if (state == PAUSED) {
                text.setString("PAUSED\nPress ENTER");
                window.draw(text);
            }

            if (state == GAMEOVER) {
                text.setString("GAME OVER\nPress ENTER");
                window.draw(text);
            }
        }

        window.display();
    }

    return 0;
}
