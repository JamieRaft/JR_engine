#include <JREngine.h>
#include <Game.h>

int main() {
    JR::JREngine engine;

    if (!engine.Initialise("JREngine")) return 1;
 
  
    
    JRgame::DemoGame game(24, 48, 85);
    return  engine.Run(game);
}
