#include "../include/AccountBook.h"

namespace netcom::AccountBook {

bool getAccountNameValid([[maybe_unused]] const std::string_view accountName)
{
    // NETCOM_STUB
    return false;
}

std::string getExternalAccountName([[maybe_unused]] const std::string_view currencyCode)
{
    // NETCOM_STUB
    return {};
}

std::string getClearingAccountName([[maybe_unused]] const std::string_view currencyCode)
{
    // NETCOM_STUB
    return {};
}

LedgerDefinitions::AccountKindType getAccountKindType(
    [[maybe_unused]] const std::string_view accountName)
{
    // NETCOM_STUB
    return LedgerDefinitions::AccountKindType::UNKNOWN;
}

AccountBook::AccountBook()
    : accountStates()
    , holdStates()
{
    // NETCOM_STUB
}

AccountBook::~AccountBook() {}

bool AccountBook::addAccount([[maybe_unused]] const AccountState &accountState)
{
    // NETCOM_STUB
    return false;
}

bool AccountBook::addHold([[maybe_unused]] const HoldState &holdState)
{
    // NETCOM_STUB
    return false;
}

LedgerDefinitions::LedgerStatusType AccountBook::openAccount(
    [[maybe_unused]] const std::string &accountName,
    [[maybe_unused]] const std::string &ownerName,
    [[maybe_unused]] const Money::Money &openingAmount,
    [[maybe_unused]] BookEntry &bookEntry)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType AccountBook::deposit(
    [[maybe_unused]] const std::string &accountName,
    [[maybe_unused]] const Money::Money &amount,
    [[maybe_unused]] BookEntry &bookEntry)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType AccountBook::withdraw(
    [[maybe_unused]] const std::string &accountName,
    [[maybe_unused]] const Money::Money &amount,
    [[maybe_unused]] BookEntry &bookEntry)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType AccountBook::transfer(
    [[maybe_unused]] const std::string &fromAccountName,
    [[maybe_unused]] const std::string &toAccountName,
    [[maybe_unused]] const Money::Money &amount,
    [[maybe_unused]] BookEntry &bookEntry)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType AccountBook::hold(
    [[maybe_unused]] const std::vector<uint8_t> &holdKey,
    [[maybe_unused]] const std::string &accountName,
    [[maybe_unused]] const Money::Money &amount,
    [[maybe_unused]] BookEntry &bookEntry)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType AccountBook::credit(
    [[maybe_unused]] const std::vector<uint8_t> &holdKey,
    [[maybe_unused]] const std::string &accountName,
    [[maybe_unused]] const Money::Money &amount,
    [[maybe_unused]] BookEntry &bookEntry)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType AccountBook::settle(
    [[maybe_unused]] const std::vector<uint8_t> &holdKey, [[maybe_unused]] BookEntry &bookEntry)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType AccountBook::release(
    [[maybe_unused]] const std::vector<uint8_t> &holdKey, [[maybe_unused]] BookEntry &bookEntry)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType AccountBook::applyEntry(
    [[maybe_unused]] const BookEntry &bookEntry)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

bool AccountBook::getAccountState([[maybe_unused]] const std::string &accountName,
                                  [[maybe_unused]] AccountState &accountState) const
{
    // NETCOM_STUB
    return false;
}

bool AccountBook::getHoldState([[maybe_unused]] const std::vector<uint8_t> &holdKey,
                               [[maybe_unused]] HoldState &holdState) const
{
    // NETCOM_STUB
    return false;
}

std::vector<AccountState> AccountBook::getAccountStates() const
{
    // NETCOM_STUB
    return {};
}

std::vector<HoldState> AccountBook::getHoldStates() const
{
    // NETCOM_STUB
    return {};
}

std::map<std::string, int64_t> AccountBook::getCurrencyTotals() const
{
    // NETCOM_STUB
    return {};
}

bool AccountBook::getConserved() const
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::AccountBook
