/*****************************************************************//**
 * \file   TradingApplication.h
 * \brief  Trading-platform specialization of the reusable Vulkan application
 * 
 * \author elija
 * \date   September 2026
 *********************************************************************/

#ifndef TRADING_APPLICATION_H
#define TRADING_APPLICATION_H

#include <cstdint>
#include <atomic>
#include <iostream>
#include <thread>
#include <chrono>

#include "containers/SPSCQueue.h"
#include "market/MarketData.h"
#include "core/Application.h"

/**
 * @brief Connects the trading-domain processing to generic Engine frame loop.
 * 
 * Market feeds, order books and tick processing belogn here
 * 
 */

class TradingApplication final : public Application {		//final primarily prevents further inheritance. It may permit devirtualization, but a performance improvement is not guaranteed.
public:
	TradingApplication() = default;
	~TradingApplication() override;

	void run();

protected:
	/**
	 * @brief Performs trading-specific work at the beginning of a safe frame.
	 *
	 * The market-data queue will be drained here.
	 */
	void onFrameStart(std::uint32_t frameIndex) override;

private:

	void startSimulatedFeed();
	void stopSimulatedFeed();
	void simulatedFeedLoop();

	std::atomic<bool> m_stopFeed{ false };
	std::thread m_feedThread{};
	std::uint64_t m_droppedUpdates{ 0 }; //Written and read only by the producer thread

	SPSCQueue<L2OrderUpdate, 8> m_marketUpdates{};	//Holds the latest update between producer and consumer
	L2OrderUpdate m_latestUpdate{};					//Stores the most recently conusmed update as CPU-side market state
	bool m_hasLatestUpdate{ false };				//Distinguishes "no update received yet" from real update whose fields happen to be 0
};

#endif	//TRADING_APPLICATION_H



