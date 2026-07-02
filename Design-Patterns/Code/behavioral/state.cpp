#include "demo_utils.h"
#include <iostream>
#include <memory>
#include <string>

namespace behavioral::state {

class Player;

class State {
public:
    virtual ~State() = default;
    virtual void pressPlay(Player& player) = 0;
    virtual std::string name() const = 0;
};

class Player {
public:
    Player() : state_(makeStopped()) {}

    void setState(std::unique_ptr<State> state) {
        state_ = std::move(state);
        std::cout << "State -> " << state_->name() << '\n';
    }

    void pressPlay() { state_->pressPlay(*this); }

    static std::unique_ptr<State> makeStopped();
    static std::unique_ptr<State> makePlaying();

private:
    std::unique_ptr<State> state_;
};

class StoppedState : public State {
public:
    void pressPlay(Player& player) override {
        player.setState(Player::makePlaying());
    }
    std::string name() const override { return "Stopped"; }
};

class PlayingState : public State {
public:
    void pressPlay(Player& player) override {
        player.setState(Player::makeStopped());
    }
    std::string name() const override { return "Playing"; }
};

std::unique_ptr<State> Player::makeStopped() { return std::make_unique<StoppedState>(); }
std::unique_ptr<State> Player::makePlaying() { return std::make_unique<PlayingState>(); }

void run() {
    demo::section("State");
    Player player;
    player.pressPlay();
    player.pressPlay();
}

}  // namespace behavioral::state
