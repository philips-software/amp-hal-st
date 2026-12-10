#ifndef HAL_ST_GAP_PERIPHERAL_ST_HPP
#define HAL_ST_GAP_PERIPHERAL_ST_HPP

#include "hal_st/middlewares/ble_middleware/GapSt.hpp"
#include "infra/util/BoundedVector.hpp"
#include <optional>

namespace hal
{
    class GapPeripheralSt
        : public services::GapPeripheral
        , public GapSt
    {
    public:
        GapPeripheralSt(hal::HciEventSource& hciEventSource, const Configuration& configuration);

        // Implementation of GapPeripheral
        services::GapAddress GetAddress() const override;
        services::GapAddress GetIdentityAddress() const override;
        void SetIdentityAddress(services::GapAddress address) override;
        void SetAdvertisementData(infra::ConstByteRange data) override;
        infra::ConstByteRange GetAdvertisementData() const override;
        void SetScanResponseData(infra::ConstByteRange data) override;
        infra::ConstByteRange GetScanResponseData() const override;
        void Advertise(services::GapAdvertisementType type, AdvertisementIntervalMultiplier multiplier) override;
        void Standby() override;
        void SetConnectionParameters(const services::GapConnectionParameters& connParam) override;
        void SetDeviceName(infra::BoundedConstString name) override;

        // Implementation of GapPairing
        void AllowPairing(bool allow) override;

    protected:
        // Implementation of GapSt
        services::GapState DetermineCurrentState() const override;
        void HandleHciDisconnectEvent(const hci_disconnection_complete_event_rp0& event) override;
        void HandleHciLeEnhancedConnectionCompleteEvent(const hci_le_enhanced_connection_complete_event_rp0& event) override;

    private:
        void UpdateAdvertisementData();
        void UpdateState(services::GapState newstate);
        void UpdateResolvingList();
        void ClearResolvingList();
        void Initialize(const Configuration& configuration);
        bool IsPrivacyEnabled() const;
        services::GapAddress ReadLocalResolvablePrivateAddress() const;

    private:
        services::GapState state = services::GapState::standby;
        bool allowPairing = true;
        services::GapAddress advertisingPeer{};
        std::optional<services::GapAddress> lastAdvertisingAddress;

        infra::BoundedVector<uint8_t>::WithMaxSize<maxAdvertisementDataSize> advertisementData;
        infra::BoundedVector<uint8_t>::WithMaxSize<maxScanResponseDataSize> scanResponseData;

        virtual void StartedAdvertising(infra::BoundedConstString functionName) {};
        virtual void ReceivedNumberOfBondedAddresses(uint8_t numberOfBondedAddresses) {};

        const Whitelist_Identity_Entry_t dummyPeer{ 0x01, { 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF } };
    };
}

#endif
