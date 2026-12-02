// Copyright (c) 2026 Ian Pike.
// SPDX-License-Identifier: LicenseRef-Azoth-Public-1.0 OR LicenseRef-Azoth-Commercial
//
// Licensed under the Azoth Public License, Version 1.0 (the "License"). You may
// not use this file except in compliance with the License. You may obtain a copy
// of the License in LICENSES/LicenseRef-Azoth-Public-1.0.txt or in a LICENSE
// file at the root of the repository or package that contains this file.
//
// Unless a Commercial License covers it, copying, modifying, distributing,
// deploying, installing, or running this file, or Training an AI System on it,
// with notice of the License accepts the License as its Section 8 provides. The
// License allows noncommercial use only, requires everything built from this
// file, including trained models and their weights, to be shared under the
// License with its source, and forbids Military Use and License Washing. Text
// and data mining of this file is reserved under Section 11.5 of the License.
//
// This file is provided "AS IS", WITHOUT WARRANTY OF ANY KIND. See the License
// for the terms governing it.
//
// Commercial licensing: ianpike98cs@gmail.com.

#include "azoth/mutex/adaptive_mutex.hpp"
#include "azoth/core/stl/vector.hpp"

#include <gtest/gtest.h>

#include <mutex>
#include <thread>

namespace azo
{
	namespace
	{
		TEST(AdaptiveMutex, MutualExclusionUnderContention)
		{
			adaptive_mutex mutex;
			constexpr int threadCount = 8;
			constexpr int perThread	  = 100000;

			long long counter = 0;
			azo::vector<std::thread> threads;
			threads.reserve(threadCount);
			for (int t = 0; t < threadCount; ++t)
			{
				threads.emplace_back(
					[&]
					{
						for (int i = 0; i < perThread; ++i)
						{
							std::scoped_lock const guard(mutex);
							++counter; // torn without real mutual exclusion
						}
					});
			}

			for (std::thread & thread : threads)
			{
				thread.join();
			}

			EXPECT_EQ(counter, static_cast<long long>(threadCount) * perThread);
		}

		TEST(AdaptiveMutex, TryLockFailsWhileHeld)
		{
			adaptive_mutex mutex;
			mutex.lock();
			EXPECT_FALSE(mutex.try_lock());
			mutex.unlock();

			ASSERT_TRUE(mutex.try_lock());
			mutex.unlock();
		}
	} // namespace
} // namespace azo
