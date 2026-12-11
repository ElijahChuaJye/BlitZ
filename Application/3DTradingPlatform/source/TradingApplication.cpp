/*****************************************************************//**
 * \file   TradingApplication.cpp
 * \brief  Trading Application implementations
 * 
 * \author elija
 * \date   September 2026
 *********************************************************************/
#include "TradingApplication.h"

//Deconstructor that is overriding
TradingApplication::~TradingApplication() {
	stopSimulatedFeed();

}

void TradingApplication::startSimulatedFeed() {
	//First parameter to see if it set to be writiing. False means no written
	//memory_order_relaxed meaning that producer can safely read the flag while main thread writes it
	m_stopFeed.store(false, std::memory_order_relaxed);

	// Start simulatedFeedLoop on a new thread, passing this object so the member
	// function can access the queue and stop flag.
	m_feedThread = std::thread(&TradingApplication::simulatedFeedLoop, this);
}

void TradingApplication::stopSimulatedFeed() {

	//True means stop writing
	m_stopFeed.store(true, std::memory_order_relaxed);

	// A thread can finish and still be joinable; join waits for it and releases its thread handle.
	if (m_feedThread.joinable()) {
		m_feedThread.join();
	}
}

void TradingApplication::simulatedFeedLoop() {
	using namespace std::chrono_literals;

	std::uint64_t sequence = 0;
	double price = 100.00;

	// Load returns the current stop request. Relaxed is enough because the queue
	// uses its own acquire/release operations to publish market updates.
	while (!m_stopFeed.load(std::memory_order_relaxed)) {
		L2OrderUpdate update{};
		update.price = price;
		update.quantity = 1.0 + static_cast<double>(sequence % 20);
		update.timestamp = sequence;
		update.orderCount = 1;
		update.side = (sequence % 2 == 0) ? OrderSide::buy : OrderSide::sell;

		if (!m_marketUpdates.push(update)) {
			++m_droppedUpdates;
		}

		price += (sequence % 2 == 0) ? 0.01 : -0.01;
		++sequence;

		std::this_thread::sleep_for(100ms);
	}
}

void TradingApplication::onFrameStart(std::uint32_t frameIndex){
	(void)frameIndex;

	L2OrderUpdate update{};	// Receives each queued market update as pop() drains the queue.

	while(m_marketUpdates.pop(update)) {

		m_latestUpdate = update;
		m_hasLatestUpdate = true;

	}

}

void TradingApplication::run() {
	startSimulatedFeed();
	Application::run();
}
