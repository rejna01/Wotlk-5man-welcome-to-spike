#include "Chat.h"
#include "World.h"
#include "ScriptMgr.h"

using namespace Acore::ChatCommands;

class qol_rates_commands : public CommandScript
{
public:
    qol_rates_commands() : CommandScript("qol_rates_commands") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable commandTable =
        {
            { "setrates", HandleSetRatesCommand, SEC_ADMINISTRATOR, Console::Yes }
        };
        return commandTable;
    }

    static bool HandleSetRatesCommand(ChatHandler* handler, const char* args)
    {
        if (!*args)
        {
            handler->SendSysMessage("Pouziti: .setrates <xpRate> <dropRate>");
            handler->SetSentErrorMessage(true);
            return false;
        }

        float xpRate, dropRate;
        if (sscanf(args, "%f %f", &xpRate, &dropRate) < 2)
        {
            handler->PSendSysMessage("Chyba: .setrates <xpRate> <dropRate>");
            return false;
        }

        sWorld->setRate(RATE_XP_KILL, xpRate);
        sWorld->setRate(RATE_XP_QUEST, xpRate);
        sWorld->setRate(RATE_XP_EXPLORE, xpRate);

        sWorld->setRate(RATE_DROP_ITEM_POOR, dropRate);
        sWorld->setRate(RATE_DROP_ITEM_NORMAL, dropRate);
        sWorld->setRate(RATE_DROP_ITEM_UNCOMMON, dropRate);
        sWorld->setRate(RATE_DROP_ITEM_RARE, dropRate);
        sWorld->setRate(RATE_DROP_ITEM_EPIC, dropRate);
        sWorld->setRate(RATE_DROP_ITEM_LEGENDARY, dropRate);
        sWorld->setRate(RATE_DROP_MONEY, dropRate);

        handler->PSendSysMessage("Rates nastaveny: XP x%.1f, Loot x%.1f", (double)xpRate, (double)dropRate);
        return true;
    }
};

void AddQolRatesScripts()
{
    new qol_rates_commands();
}