/**
 * @file NetworkRetry.hpp
 * @brief Shared classification of temporary service failures for bounded retries.
 * @author Caleb Buahin <caleb.buahin@gmail.com>
 * @date 2026
 * @copyright Copyright (c) 2026 Caleb Buahin. All rights reserved.
 * @license GPL-3.0-or-later
 */
#pragma once
#include <QNetworkReply>

namespace OpenSWMM::Data
{
/** @brief Whether a finished reply failed for a reason that a bounded retry may clear.
 * @details Rate limiting (429), server and gateway failures (500, 502, 503, 504) and network
 * timeouts. The National Map catalogue answers 504 whenever a query exceeds its API gateway's
 * 29-second limit, and the same query often succeeds on the next attempt. Cancellation and
 * size-limit aborts (OperationCanceledError) are final and never retried.
 * @param[in] status HTTP status code, or 0 when no response header arrived.
 * @param[in] error The reply's error code.
 * @return true when the request may be repeated. */
inline bool isTransientFailure(int status, QNetworkReply::NetworkError error)
{
    return status == 429 || status == 500 || status == 502 || status == 503 || status == 504 ||
           error == QNetworkReply::TimeoutError ||
           error == QNetworkReply::TemporaryNetworkFailureError;
}
} // namespace OpenSWMM::Data
