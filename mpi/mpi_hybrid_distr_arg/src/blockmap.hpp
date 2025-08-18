// Copyright 2025 ECCI-UCR CC-BY-4
#pragma once

/**
 * @brief Return the data where worker identified by rank must start according
 * to the block mapping algorithm. The worker must belong to a team of workers
 * processing a range of data identified as [begin, end[
 *
 * @param rank The number of execution threads or processes. Must be non-negative.
 * @param end The positive amount of data to be processed among workers.
 * @param workers The number of workers processing the data. Must be 1 or more.
 * @param begin The start index of the data to process. Must be non-negative
 * @return int The index where worker identified by rank must start
 * @remark If provided data is invalid, an assert may be fired or an invalid
 * result is provided
 */
int start(const int rank, const int end, const int workers,
    const int begin = 0);

/**
 * @brief Return the data where worker identified by rank must finish according
 * to the block mapping algorithm. The worker must not process the data indexed
 * by the returned value. Worker must process the [start(), finish()[ range.
 *
 * @see start()
 */
int finish(const int rank, const int end, const int workers, const int begin);
