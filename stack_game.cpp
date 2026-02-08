#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

using namespace sf;
using namespace std;

// ===== STACK =====
vector<int> arr(5, 0);
int top = -1;
bool gameOver = false;

// ===== UTILS =====
bool isPowertwo(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

Color getColor(int value) {
    switch (value) {
        case 2: return Color::Green;
        case 4: return Color::Cyan;
        case 8: return Color::Blue;
        case 16: return Color::Yellow;
        case 32: return Color(255, 0, 255);
        case 64: return Color::Red;
        default: return Color(200, 200, 200);
    }
}

// ===== GAME LOGIC =====
void push(int value) {
    if (!isPowertwo(value) || value < 2 || gameOver)
        return;

    if (top < 4)
        arr[++top] = value;
    else {
        gameOver = true;
        return;
    }

    for (int i = top; i >= 1; i--) {
        if (arr[i] == arr[i - 1]) {
            arr[i - 1] *= 2;
            for (int j = i; j < top; j++)
                arr[j] = arr[j + 1];
            top--;
            i++;
        }
    }
}

// ===== MAIN =====
int main() {
    RenderWindow window(VideoMode(400, 600), "Stack Merge Game");
    window.setFramerateLimit(60);

    Font font;
    font.loadFromFile("arial.ttf");

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::KeyPressed && !gameOver) {
                if (event.key.code == Keyboard::Num2) push(2);
                if (event.key.code == Keyboard::Num4) push(4);
                if (event.key.code == Keyboard::Num8) push(8);
            }
        }

        window.clear(Color::Black);

        // Title
        Text title("STACK MERGE GAME", font, 24);
        title.setPosition(70, 20);
        window.draw(title);

        // Draw stack
        for (int i = 0; i <= top; i++) {
            RectangleShape block(Vector2f(200, 60));
            block.setPosition(100, 500 - i * 70);
            block.setFillColor(getColor(arr[i]));
            window.draw(block);

            Text valueText(to_string(arr[i]), font, 24);
            valueText.setFillColor(Color::Black);
            valueText.setPosition(185, 515 - i * 70);
            window.draw(valueText);
        }

        // Game over
        if (gameOver) {
            Text over("GAME OVER", font, 32);
            over.setFillColor(Color::Red);
            over.setPosition(110, 280);
            window.draw(over);
        }

        window.display();
    }
    return 0;
}
