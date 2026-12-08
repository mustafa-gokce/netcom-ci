#include "../include/Money.h"

namespace netcom::Money {

std::string_view fromMoneyStatusType([[maybe_unused]] const MoneyStatusType moneyStatusType)
{
    // NETCOM_STUB
    return {};
}

MoneyStatusType toMoneyStatusType([[maybe_unused]] const std::string_view moneyStatusType)
{
    // NETCOM_STUB
    return MoneyStatusType::UNKNOWN;
}

bool getMinorUnitCount([[maybe_unused]] const std::string_view currencyCode,
                       [[maybe_unused]] size_t &minorUnitCount)
{
    // NETCOM_STUB
    return false;
}

Money::Money()
    : amount(0)
    , currencyCode()
{
    // NETCOM_STUB
}

Money::Money(const int64_t amount, const std::string_view currencyCode)
    : amount(amount)
    , currencyCode(currencyCode)
{
    // NETCOM_STUB
}

MoneyStatusType Money::add([[maybe_unused]] const Money &money, [[maybe_unused]] Money &sum) const
{
    // NETCOM_STUB
    return MoneyStatusType::UNKNOWN;
}

MoneyStatusType Money::subtract([[maybe_unused]] const Money &money,
                                [[maybe_unused]] Money &difference) const
{
    // NETCOM_STUB
    return MoneyStatusType::UNKNOWN;
}

MoneyStatusType Money::negate([[maybe_unused]] Money &negated) const
{
    // NETCOM_STUB
    return MoneyStatusType::UNKNOWN;
}

int64_t Money::getAmount() const
{
    // expose the amount in minor units
    return this->amount;
}

std::string Money::getCurrencyCode() const
{
    // expose the currency code
    return this->currencyCode;
}

bool Money::getValid() const
{
    // NETCOM_STUB
    return false;
}

bool Money::getEqual([[maybe_unused]] const Money &money) const
{
    // NETCOM_STUB
    return false;
}

std::string Money::getText() const
{
    // NETCOM_STUB
    return {};
}

std::vector<uint8_t> Money::getBytes() const
{
    // NETCOM_STUB
    return {};
}

MoneyStatusType readMoney([[maybe_unused]] const uint8_t *data,
                          [[maybe_unused]] const size_t size,
                          [[maybe_unused]] Money &money)
{
    // NETCOM_STUB
    return MoneyStatusType::UNKNOWN;
}

} // namespace netcom::Money
