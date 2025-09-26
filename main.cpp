#include <iostream>
#include <dpp/dpp.h>

const std::string BOT_TOKEN = "YOUR_BOT_TOKEN";

int main() {

    dpp::cluster bot("YOUR_BOT_TOKEN");

    bot.on_log(dpp::utility::cout_logger());

    //Allows the bot to respond to slash commands
    //and replies with "Pong!" when the "/ping" command is used
    bot.on_slashcommand([](const dpp::slashcommand_t& event) {
        if (event.command.get_command_name() == "ping") {
            event.reply("Pong!");
        }
    });

    //Register the slash command when the bot is ready
    //and print a message to the console
    bot.on_ready([&bot](const dpp::ready_t& event) {
            bot.global_commands_create(dpp::slashcommand("ping", "Replies with Pong!", bot.me.id));
            std::cout << "Bot is ready!" << std::endl;
    });

    bot.start(dpp::st_wait);

    return 0;
}