// Copyright (c) 2021 LootLocker

#pragma once

#include "CoreMinimal.h"
#include "JsonObjectConverter.h"
#include "ServerAPI/LootLockerServerAssetRequest.h"
#include "ServerAPI/LootLockerServerAuthRequest.h"
#include "ServerAPI/LootLockerServerPublisherAccountRequest.h"
#include "ServerAPI/LootLockerServerBalanceRequest.h"
#include "ServerAPI/LootLockerServerCatalogRequest.h"
#include "ServerAPI/LootLockerServerCharacterProgressionRequest.h"
#include "ServerAPI/LootLockerServerCharacterRequest.h"
#include "ServerAPI/LootLockerServerConnectedAccountsRequest.h"
#include "ServerAPI/LootLockerServerCurrencyRequest.h"
#include "ServerAPI/LootLockerServerDropTableRequest.h"
#include "ServerAPI/LootLockerServerFriendsRequest.h"
#include "ServerAPI/LootLockerServerGameProgressionRequest.h"
#include "ServerAPI/LootLockerServerHeroRequest.h"
#include "ServerAPI/LootLockerServerInstanceProgressionRequest.h"
#include "ServerAPI/LootLockerServerItemRequestHandler.h"
#include "ServerAPI/LootLockerServerLeaderboardArchiveRequestHandler.h"
#include "ServerAPI/LootLockerServerLeaderboardRequest.h"
#include "ServerAPI/LootLockerServerMetadataRequest.h"
#include "ServerAPI/LootLockerServerNotificationsRequest.h"
#include "ServerAPI/LootLockerServerReferralRequest.h"
#include "ServerAPI/LootLockerServerOAuthRequest.h"
#include "ServerAPI/LootLockerServerPlayerFileRequest.h"
#include "ServerAPI/LootLockerServerPlayerInventoryRequest.h"
#include "ServerAPI/LootLockerServerPlayerProgressionRequest.h"
#include "ServerAPI/LootLockerServerPlayerRequest.h"
#include "ServerAPI/LootLockerServerStorageRequest.h"
#include "ServerAPI/LootLockerServerTriggerRequest.h"

class LOOTLOCKERSERVERSDK_API ULootLockerServerForCpp : public UObject
{
public:
    
    //==================================================
    // Authentication
    //==================================================
    /// @addtogroup Authentication
    /// @{
    
    /**
     * Start a session connecting to the LootLocker services with the server API key
     *
     * @param OnCompletedRequest Delegate for handling the response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString StartSession(const FLootLockerServerAuthResponseDelegate& OnCompletedRequest);

    /**
     * Keep the session alive, you should call this endpoint at least once per hour, to extend your tokens lifetime.
     *
     * @param OnCompletedRequest Delegate for handling the response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString MaintainSession(const FLootLockerServerMaintainSessionResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    /// @addtogroup PublisherAccount
    /// @{

    /**
     * Log in to a publisher account and receive a publisher session.
     *
     * The publisher session is not a game session. Use PublisherAccountExchangeSession to turn it into one.
     *
     * @param Request The credential and the game it is scoped to
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString PublisherAccountLogin(const FLootLockerServerPublisherAccountLoginRequest& Request, const FLootLockerServerPublisherAccountSessionResponseDelegate& OnCompletedRequest);

    /**
     * Exchange a publisher session for a game session.
     *
     * @param Request The game to open a session in and the publisher session token
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString PublisherAccountExchangeSession(const FLootLockerServerPublisherAccountExchangeSessionRequest& Request, const FLootLockerServerPublisherAccountExchangeSessionResponseDelegate& OnCompletedRequest);

    /**
     * Revoke a publisher session and every game session it minted.
     *
     * @param PublisherToken The publisher session token from login
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString PublisherAccountRevokeSession(const FString& PublisherToken, const FLootLockerServerResponseCallback& OnCompletedRequest);

    /**
     * List the caller's live publisher sessions, each with the game sessions it minted.
     *
     * @param PublisherToken The publisher session token from login
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString PublisherAccountListSessions(const FString& PublisherToken, const FLootLockerServerPublisherAccountListSessionsResponseDelegate& OnCompletedRequest);

    /**
     * Complete a remote-login lease with a signed-in publisher session.
     *
     * @param Request The lease code and the publisher session token
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString PublisherAccountCompleteLease(const FLootLockerServerPublisherAccountCompleteLeaseRequest& Request, const FLootLockerServerPublisherAccountCompleteLeaseResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Token Exchange
    //==================================================
    /// @addtogroup TokenExchange
    /// @{

    /**
     Get a new active game api session token for the player holding the supplied game api session token

     This will allow the server to make requests to the game api on behalf of the user corresponding to the original token.
     
     @param GameApiSessionToken The session token for a current game api session to use in exchange for a new one
     @param OnCompletedRequest Delegate for handling the response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GameApiTokenExchange(const FString& GameApiSessionToken, const FLootLockerServerTokenExchangeResponseDelegate& OnCompletedRequest);

    /**
     Get a new active game api session token for the specified player

     This will allow the server to make requests to the game api on behalf of the specified user.
     
     @param PlayerUlid The ulid of the player you wish to impersonate
     @param OnCompletedRequest Delegate for handling the response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GameApiUserImpersonation(const FString& PlayerUlid, const FLootLockerServerTokenExchangeResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Leaderboards
    //==================================================
    /// @addtogroup Leaderboard
    /// @{
    
    /**
     * List information about all leaderboards in the game
     *
     * @param OnCompletedRequest Delegate for handling the response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ListLeaderboards(const FLootLockerServerListLeaderboardsResponseDelegate& OnCompletedRequest);
    
    /**
     * List information about all leaderboards in the game
     *
     * @param Count Optional: The count of items you want to retrieve.
     * @param After Optional: Used for pagination, id from which the pagination starts from.
     * @param OnCompletedRequest Delegate for handling the response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ListLeaderboards(int32 Count, int32 After, const FLootLockerServerListLeaderboardsResponseDelegate& OnCompletedRequest);

    /**
     * Get information about a given leaderboard.
     *
     * @param LeaderboardKey The key of the leaderboard to get information for
     * @param OnCompletedRequest Delegate for handling the response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetLeaderboard(const FString& LeaderboardKey, const FLootLockerServerGetLeaderboardResponseDelegate& OnCompletedRequest);

    /**
     * Create a new leaderboard with the provided details.
     *
     * @param LeaderboardKey Unique key for the leaderboard
     * @param Name Name of the leaderboard
     * @param Type Type of the leaderboard
     * @param HasMetadata Whether the leaderboard has metadata
     * @param DirectionMethod Sort order (Ascending or Descending), based on whether highest rank is lowest or highest number
     * @param EnableGameApiWrites Whether the Game API is permitted to write to this leaderboard
     * @param OverwriteScoreOnSubmit Submitting a new score for member will always overwrite their existing score on leaderboard
     * @param OnCompletedRequest Delegate for handling the response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString CreateLeaderboard(FString LeaderboardKey, FString Name, ELootLockerServerLeaderboardType Type, bool HasMetadata, ELootLockerServerLeaderboardDirection DirectionMethod, bool EnableGameApiWrites, bool OverwriteScoreOnSubmit, const FLootLockerServerCreateLeaderboardResponseDelegate& OnCompletedRequest);

    /**
     * List assets with configurable response data. Use this to limit the fields returned in the response and improve performance.
     * Lightweight alternative for retrieving assets where only selected data is needed
     * @param Request Request payload specifying includes/excludes/filters
     * @param PerPage Optional: page size (ignored if 0 or negative)
     * @param Page Optional: page index (ignored if 0 or negative)
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     *
     * @deprecated Deprecated on 2026-07-17. Use the overload with OrderBy and OrderDirection parameters instead.
     */
    static FString ListAssets(const FLootLockerServerListAssetsRequest& Request, int PerPage, int Page, const FLootLockerServerListAssetsResponseDelegate& OnCompletedRequest);

    /**
     * List assets with configurable response data and optional sorting. Use this to limit the fields returned in the response and improve performance.
     * Lightweight alternative for retrieving assets where only selected data is needed
     * @param Request Request payload specifying includes/excludes/filters
     * @param PerPage Optional: page size (ignored if 0 or negative)
     * @param Page Optional: page index (ignored if 0 or negative)
     * @param OrderBy Optional: field to order the asset list by (None, Id, Name, Created_at, Updated_at)
     * @param OrderDirection Optional: direction to order the asset list (None, Asc, Desc)
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ListAssets(const FLootLockerServerListAssetsRequest& Request, int PerPage, int Page, ELootLockerServerOrderAssetListBy OrderBy, ELootLockerServerOrderAssetListDirection OrderDirection, const FLootLockerServerListAssetsResponseDelegate& OnCompletedRequest);

    /**
    * List assets with default parameters (no filters, first page, default page size)
    * Lightweight alternative for retrieving assets where only selected data is needed
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString ListAssetsWithDefaultParameters(const FLootLockerServerListAssetsResponseDelegate& OnCompletedRequest);

    /**
     * List contexts with pagination support
     *
     * @param PerPage Optional: page size (ignored if 0 or negative)
     * @param Page Optional: page index (ignored if 0 or negative)
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ListContexts(int PerPage, int Page, const FLootLockerServerListContextsResponseDelegate& OnCompletedRequest);

    /**
     * Update an existing leaderboard with the provided details.
     *
     * @param LeaderboardKey The key of the leaderboard to update
     * @param NewLeaderboardKey The unique key to set for the leaderboard, if you do not want to change it then set it to the same as LeaderboardKey
     * @param Name Name of the leaderboard
     * @param DirectionMethod Sort order (Ascending or Descending), based on whether highest rank is lowest or highest number
     * @param EnableGameApiWrites Whether the Game API is permitted to write to this leaderboard
     * @param OverwriteScoreOnSubmit Submitting a new score for member will always overwrite their existing score on leaderboard
     * @param OnCompletedRequest Delegate for handling the response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString UpdateLeaderboard(FString LeaderboardKey, FString NewLeaderboardKey, FString Name, ELootLockerServerLeaderboardDirection DirectionMethod, bool EnableGameApiWrites, bool OverwriteScoreOnSubmit, const FLootLockerServerUpdateLeaderboardResponseDelegate& OnCompletedRequest);

    /**
     * Delete an existing leaderboard
     *
     * @param LeaderboardKey The key of the leaderboard to delete
     * @param OnCompletedRequest Delegate for handling the response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString DeleteLeaderboard(FString LeaderboardKey, const FLootLockerServerDeleteLeaderboardResponseDelegate& OnCompletedRequest);

    /**
     * Submit a score to the given leaderboard
     *
     * @param LeaderboardKey The key of the leaderboard to submit scores to
     * @param MemberID The ID of the member to submit the score for
     * @param Score The score to submit
     * @param Metadata Metadata to add to the score (will only be used if the leaderboard has metadata enabled)
     * @param OnCompletedRequest Delegate for handling the response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SubmitScore(FString LeaderboardKey, FString MemberID, int Score, FString Metadata, const FLootLockerServerLeaderboardSubmitScoreResponseDelegate& OnCompletedRequest);

    /**
     * Increment a member's score on the given leaderboard by the specified amount.
     *
     * @param LeaderboardKey The key of the leaderboard to increment the score on
     * @param MemberID The ID of the member whose score to increment. For player type leaderboards this is the PlayerID, for generic type leaderboards it can be any string.
     * @param Amount The amount to increment the score by
     * @param OnCompletedRequest Delegate for handling the response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString IncrementScore(FString LeaderboardKey, FString MemberID, int Amount, const FLootLockerServerLeaderboardIncrementScoreResponseDelegate& OnCompletedRequest);

    /**
     * For all leaderboards that this member has scores on, get the score, member information, rank, score, and metadata (if metadata is enabled on that leaderboard), as well as player information if the leaderboard is of type player.
     *
     * @param MemberID The ID of the member to submit the score for     
     * @param OnCompletedRequest Delegate for handling the response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetAllMemberRanks(FString MemberID, const FLootLockerServerGetAllMemberRanksResponseDelegate& OnCompletedRequest);

    /**
     * For all leaderboards that this member has scores on, get the score, member information, rank, score, and metadata (if metadata is enabled on that leaderboard), as well as player information if the leaderboard is of type player, using pagination settings.
     *
     * @param MemberID The ID of the member to get the scores for. For player type leaderboards this is the PlayerID, for Generic type leaderboards it can be any string so you need to know what/who you want to submit for.
     * @param Count Number of members returned per page
     * @param After Cursor for pagination, a cursor will be returned in the response
     * @param OnCompletedRequest Delegate for handling the response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPaginatedAllMemberRanks(FString MemberID, const int Count, const int After, const FLootLockerServerGetAllMemberRanksResponseDelegate& OnCompletedRequest);

    /**
     * From the requested leaderboard get <count> number of scores. The list of scores has member information, rank, score, and metadata (if metadata is enabled on that leaderboard) for the given leaderboard. If leaderboard is of type player a player will also be in the response.
     * Results are sorted in ascending order.
     * Maximum allowed members to query for at a time is currently 2000. 
     *
     * @param LeaderboardKey the key of the leaderboard you want to connect to.
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetScoresFromLeaderboard(FString LeaderboardKey, const FLootLockerServerGetScoresFromLeaderboardResponseDelegate& OnCompletedRequest);

    /**
     * From the requested leaderboard get <count> number of scores. The list of scores has member information, rank, score, and metadata (if metadata is enabled on that leaderboard) for the given leaderboard. If leaderboard is of type player a player will also be in the response, using pagination settings.
     * Results are sorted in ascending order.
     * Maximum allowed scores to query for at a time is currently 2000.
     *
     * @param LeaderboardKey the key of the leaderboard you want to connect to.
     * @param Count Number of scores returned per page
     * @param After Cursor for pagination, a cursor will be returned in the response
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPaginatedScoresFromLeaderboard(FString LeaderboardKey, int Count, int After, const FLootLockerServerGetScoresFromLeaderboardResponseDelegate& OnCompletedRequest);

    /**
    * Get the schedule for the specified leaderboard
    * @param LeaderboardKey the Key of the leaderboard for which to fetch the schedule
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString GetLeaderboardSchedule(const FString& LeaderboardKey, const FLootLockerServerGetLeaderboardScheduleResponseDelegate& OnCompletedRequest);
    
    /**
    * Set the provided schedule for the specified leaderboard
    * NOTE: Cron expressions are used for setting up the schedule. These expressions follow the traditional cron spec.
    * See crontab.guru for a good resource in exploring cron expressions.
    * Additionally, we do support non-standard descriptors as follows:
    *     - @hourly: every hour at minute 00.
    *     - @daily: everyday, at midnight UTC.
    *     - @weekly: on Sunday, at midnight UTC.
    *     - @monthly: on the first day of the month, at midnight UTC.
    *     - @yearly: on the first day of the year, at midnight UTC.
    * @param Key The Key of the leaderboard for which to set the schedule
    * @param CronExpression The cron expression describing the schedule to set
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString CreateLeaderboardSchedule(const FString& LeaderboardKey, const FString& CronExpression, const FLootLockerServerGetLeaderboardScheduleResponseDelegate& OnCompletedRequest);
    
    /**
    * Remove the schedule (if any) from the specified leadeboard
    * @param Key the Key of the leaderboard for which to remove the schedule
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString DeleteLeaderboardSchedule(const FString& LeaderboardKey, const FLootLockerServerDeleteLeaderboardScheduleResponseDelegate& OnCompletedRequest);

    /**
    * Request a manual reset of a leaderboard
    * @param LeaderboardKey The Key of the leaderboard to reset
    * @param Request Request body specifying an optional name and optional scheduled time for the reset
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString RequestManualLeaderboardReset(const FString& LeaderboardKey, const FLootLockerServerCreateManualLeaderboardResetRequest& Request, const FLootLockerServerRequestManualLeaderboardResetResponseDelegate& OnCompletedRequest);

    /**
    * List all manual reset requests for a leaderboard
    * @param LeaderboardKey The Key of the leaderboard
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString ListManualLeaderboardResets(const FString& LeaderboardKey, const FLootLockerServerListManualLeaderboardResetsResponseDelegate& OnCompletedRequest);

    /**
    * Get a specific manual reset request for a leaderboard
    * @param LeaderboardKey The Key of the leaderboard
    * @param ResetId The ID of the manual reset to retrieve
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString GetManualLeaderboardReset(const FString& LeaderboardKey, const FString& ResetId, const FLootLockerServerGetManualLeaderboardResetResponseDelegate& OnCompletedRequest);

    /**
    * Cancel a pending manual reset request for a leaderboard
    * Only pending resets can be cancelled.
    * @param LeaderboardKey The Key of the leaderboard
    * @param ResetId The ID of the manual reset to cancel
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString CancelManualLeaderboardReset(const FString& LeaderboardKey, const FString& ResetId, const FLootLockerServerCancelManualLeaderboardResetResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Leaderboard Archives
    //==================================================
    /// @addtogroup Leaderboard
    /// @{

    /**
    * List the archive of a specific Leaderboard,
    * @param LeaderboardKey the Key of the Leaderboard you want the list of archives
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString ListLeaderboardArchive(const FString& LeaderboardKey, const FLootLockerServerLeaderboardArchiveResponseDelegate& OnCompletedRequest);

    /**
    * Get the specified Archive which includes details such as ranks, scores and rewards.
    * @param Key the Key of the leaderboard archive entry you want to fetch details for
    * @param Count Optional: the count of how many archive entries you want
    * @param After Optional: cursor for pagination
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString GetLeaderboardArchive(const FString& Key, int Count, const FString& After, const FLootLockerServerLeaderboardArchiveDetailResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Triggers
    //==================================================
    /// @addtogroup Triggers
    /// @{

    /**
     * Trigger the requested trigger on behalf of the provided player
     *
     * To see the configured triggers for your game, go here: https://console.lootlocker.com/triggers
     *
     * @param TriggerName The name of the trigger to invoke for the provided player
     * @param PlayerID The ID of the player to invoke the trigger for
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString InvokeTriggerForPlayer(FString TriggerName, int PlayerID, const FLootLockerServerInvokeTriggerResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Player Persistent Storage
    //==================================================
    /// @addtogroup PlayerStorage
    /// @{

    /**
     * Get the persistent storage for the provided player
     *
     * @param PlayerID The ID of the player to fetch the persistent storage for
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPersistentStorageForPlayer(int PlayerID, const FLootLockerServerGetPersistentStorageForPlayersResponseDelegate& OnCompletedRequest);

    /**
     * Get the persistent storage for all the player ids provided
     *
     * @param PlayerIDs The IDs of the players to fetch the persistent storage for
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPersistentStorageForPlayers(TArray<int> PlayerIDs, const FLootLockerServerGetPersistentStorageForPlayersResponseDelegate& OnCompletedRequest);

    /**
     * Get all the public (if any) persistent storage for the provided players
     *
     * @param PlayerIDs The IDs of the players to fetch the persistent storage for
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetEntirePublicPersistentStorageForPlayers(TArray<int> PlayerIDs, const FLootLockerServerGetPublicPersistentStorageForPlayersAndKeysResponseDelegate& OnCompletedRequest);

    /**
     * Get all the public (if any) persistent storage for the provided players, but filter the list by the provided keys
     *
     * @param PlayerIDs The IDs of the players to fetch the persistent storage for
     * @param Keys The keys to filter the persistent storage by, if empty all keys will be returned.
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPublicPersistentStorageForPlayersAndKeys(TArray<int> PlayerIDs, TArray<FString> Keys, const FLootLockerServerGetPublicPersistentStorageForPlayersAndKeysResponseDelegate& OnCompletedRequest);

    /**
     * Update the persistent storage for the provided player according to the objects provided
     *
     * @param StorageEntriesToUpdate The data to update the persistent storage with
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString UpdatePersistentStorageForPlayersAndKeys(TArray<FLootLockerServerPlayerPersistentStorageEntry_NamedSets> StorageEntriesToUpdate, const FLootLockerServerUpdatePersistentStorageForPlayersAndKeysResponseDelegate& OnCompletedRequest);

    /**
     * Delete the persistent storage for the provided keys on the provided players
     * If the request fails you will be given an error message. We recommend you make a get request on the players and keys to see what keys failed to delete.
     *
     * @param PlayerIDs The IDs of the players for whom to apply the delete
     * @param Keys The keys to delete for the provided players
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString DeletePersistentStorageForPlayersAndKeys(TArray<int> PlayerIDs, TArray<FString> Keys, const FLootLockerServerDeletePersistentStorageForPlayersAndKeysResponseDelegate& OnCompletedRequest);
    
    /// @}

    //==================================================
    // Characters
    //==================================================
    /// @addtogroup Characters
    /// @{
    
    /**
     * List all characters for this player.
     * If your game uses heroes the characters underlaying the heroes will be listed too.
     *
     * @param PlayerID The ID of the player for whom to get the characters
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPlayerCharacters(int PlayerID, const FLootLockerServerGetPlayerCharacterResponseDelegate& OnCompletedRequest);
    
    /**
     * Get the inventory for the specified player and character
     *
     * @param PlayerID The ID of the player for whom to get the character inventory
     * @param CharacterID The ID of the character on the specified player for which to get the inventory
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPlayerCharacterInventory(int PlayerID, int CharacterID, const FLootLockerServerGetCharacterInventoryResponseDelegate& OnCompletedRequest);
    
    /**
     * Get a subset of the inventory for the specified player and character using pagination settings
     *
     *
     * @param PlayerID The ID of the player for whom to get the character inventory
     * @param CharacterID The ID of the character on the specified player for which to get the inventory
     * @param Count The number of inventory items to get. Must be a value between 1 and 200
     * @param After The id of the inventory item from where to start getting inventory items (non inclusive). Set to 0 to start from the first item
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPaginatedPlayerCharacterInventory(int PlayerID, int CharacterID, int Count, int After, const FLootLockerServerGetCharacterInventoryResponseDelegate& OnCompletedRequest);
    
    /**
     * Get the full loadout for the specified player and character
     *
     * @param PlayerID The ID of the player for whom to get the character loadout
     * @param CharacterID The ID of the character on the specified player for which to get the loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPlayerCharacterLoadout(int PlayerID, int CharacterID, const FLootLockerServerGetCharacterLoadoutResponseDelegate& OnCompletedRequest);
    
    /**
     * Equip an asset instance to the loadout of specified player and character using an asset instance id
     *
     * @param PlayerID The ID of the player for whom to equip the asset instance
     * @param CharacterID The ID of the character on the specified player for whose loadout to equip the asset instance
     * @param AssetInstanceID The ID of the asset instance to equip to the specified player character's loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString EquipAssetToPlayerCharacterLoadoutByAssetInstanceId(int PlayerID, int CharacterID, int AssetInstanceID, const FLootLockerServerEquipAssetToCharacterLoadoutResponseDelegate& OnCompletedRequest);
    
    /**
     * Equip an asset instance to the loadout of specified player and character using an asset id and an asset variation id
     *
     * @param PlayerID The ID of the player for whom to equip the asset instance
     * @param CharacterID The ID of the character on the specified player for whose loadout to equip the asset instance
     * @param AssetID The ID of the asset to equip to the specified player character's loadout
     * @param AssetVariationID The ID of the variation of the specified asset to equip to the specified player character's loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString EquipAssetToPlayerCharacterLoadoutByAssetIdAndAssetVariationId(int PlayerID, int CharacterID, int AssetID, int AssetVariationID, const FLootLockerServerEquipAssetToCharacterLoadoutResponseDelegate& OnCompletedRequest);
    
    /**
     * Equip an asset instance to the loadout of specified player and character using an asset id and a rental option id
     *
     * @param PlayerID The ID of the player for whom to equip the asset instance
     * @param CharacterID The ID of the character on the specified player for whose loadout to equip the asset instance
     * @param AssetID The ID of the asset to equip to the specified player character's loadout
     * @param RentalOptionID The ID of the rental option of the specified asset to equip to the specified player character's loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString EquipAssetToPlayerCharacterLoadoutByAssetIdAndRentalOptionId(int PlayerID, int CharacterID, int AssetID, int RentalOptionID, const FLootLockerServerEquipAssetToCharacterLoadoutResponseDelegate& OnCompletedRequest);
    /**
     * Unequip an asset instance from the loadout of specified player and character using the instance id
     *
     * @param PlayerID The ID of the player for whom to unequip the asset instance
     * @param CharacterID The ID of the character on the specified player for whose loadout to unequip the asset instance
     * @param InstanceID The ID of the asset instance to unequip from the specified player character's loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString UnequipAssetFromPlayerCharacterLoadout(int PlayerID, int CharacterID, int InstanceID, const FLootLockerServerUnequipAssetFromCharacterLoadoutResponseDelegate& OnCompletedRequest);
    
    /// @}

    //==================================================
    // Heroes
    //==================================================
    /// @addtogroup Hero
    /// @{
    
    /**
     * List all heroes for this player.
     *
     * @param PlayerID The ID of the player for whom to get the heroes
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPlayerHeroes(int PlayerID, const FLootLockerServerGetPlayerHeroResponseDelegate& OnCompletedRequest);
    
    /**
     * Get the inventory for the specified player and hero
     *
     * @param PlayerID The ID of the player for whom to get the hero inventory
     * @param HeroID The ID of the hero on the specified player for which to get the inventory
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPlayerHeroInventory(int PlayerID, int HeroID, const FLootLockerServerGetHeroInventoryResponseDelegate& OnCompletedRequest);
    
    /**
     * Get a subset of the inventory for the specified player and hero using pagination settings
     *
     * @param PlayerID The ID of the player for whom to get the hero inventory
     * @param HeroID The ID of the hero on the specified player for which to get the inventory
     * @param Count The number of inventory items to get. Must be a value between 1 and 200
     * @param After The id of the inventory item from where to start getting inventory items (non inclusive). Set to 0 to start from the first item
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPaginatedPlayerHeroInventory(int PlayerID, int HeroID, int Count, int After, const FLootLockerServerGetHeroInventoryResponseDelegate& OnCompletedRequest);
    
    /**
     * Get the full loadout for the specified player and hero
     *
     * @param PlayerID The ID of the player for whom to get the hero loadout
     * @param HeroID The ID of the hero on the specified player for which to get the loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPlayerHeroLoadout(int PlayerID, int HeroID, const FLootLockerServerGetHeroLoadoutResponseDelegate& OnCompletedRequest);
    
    /**
     * Equip an asset instance to the loadout of specified player and hero using an asset instance id
     *
     * @param PlayerID The ID of the player for whom to equip the asset instance
     * @param HeroID The ID of the hero on the specified player for whose loadout to equip the asset instance
     * @param AssetInstanceID The ID of the asset instance to equip to the specified player hero's loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString EquipAssetToPlayerHeroLoadoutByAssetInstanceId(int PlayerID, int HeroID, int AssetInstanceID, const FLootLockerServerEquipAssetToHeroLoadoutResponseDelegate& OnCompletedRequest);
    
    /**
     * Equip an asset instance to the loadout of specified player and hero using an asset id and an asset variation id
     *
     * @param PlayerID The ID of the player for whom to equip the asset instance
     * @param HeroID The ID of the hero on the specified player for whose loadout to equip the asset instance
     * @param AssetID The ID of the asset to equip to the specified player hero's loadout
     * @param AssetVariationID The ID of the variation of the specified asset to equip to the specified player hero's loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString EquipAssetToPlayerHeroLoadoutByAssetIdAndAssetVariationId(int PlayerID, int HeroID, int AssetID, int AssetVariationID, const FLootLockerServerEquipAssetToHeroLoadoutResponseDelegate& OnCompletedRequest);
    
    /**
     * Equip an asset instance to the loadout of specified player and hero using an asset id and a rental option id
     *
     * @param PlayerID The ID of the player for whom to equip the asset instance
     * @param HeroID The ID of the hero on the specified player for whose loadout to equip the asset instance
     * @param AssetID The ID of the asset to equip to the specified player hero's loadout
     * @param RentalOptionID The ID of the rental option of the specified asset to equip to the specified player hero's loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString EquipAssetToPlayerHeroLoadoutByAssetIdAndRentalOptionId(int PlayerID, int HeroID, int AssetID, int RentalOptionID, const FLootLockerServerEquipAssetToHeroLoadoutResponseDelegate& OnCompletedRequest);
    /**
     * Unequip an asset instance from the loadout of specified player and hero using the instance id
     *
     * @param PlayerID The ID of the player for whom to unequip the asset instance
     * @param HeroID The ID of the hero on the specified player for whose loadout to unequip the asset instance
     * @param InstanceID The ID of the asset instance to unequip from the specified player hero's loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString UnequipAssetFromPlayerHeroLoadout(int PlayerID, int HeroID, int InstanceID, const FLootLockerServerUnequipAssetFromHeroLoadoutResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Player Inventory
    //==================================================
    /// @addtogroup AssetInstance
    /// @{
    
    /**
     * Get a list of assets that are available for all player's in the game
     *
     * Operates on assets and asset instances. For the item-based inventory, see
     * ListPlayerInventoryItems and friends, which deal with items and item templates and are a
     * separate system.
     *
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetUniversalInventory(const FLootLockerServerGetUniversalInventoryResponseDelegate& OnCompletedRequest);
    
    /**
     * Get the specified player's default character's inventory
     *
     * Operates on assets and asset instances. For the item-based inventory, see
     * ListPlayerInventoryItems and friends, which deal with items and item templates and are a
     * separate system.
     *
     * @param PlayerID The ID of the player for whom to get the inventory
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPlayerInventory(int PlayerID, const FLootLockerServerGetPlayerInventoryResponseDelegate& OnCompletedRequest);
    
    /**
     * Get the specified player's default character's inventory according to the specified pagination parameters
     *
     * Operates on assets and asset instances. For the item-based inventory, see
     * ListPlayerInventoryItems and friends, which deal with items and item templates and are a
     * separate system.
     *
     * @param PlayerID The ID of the player for whom to get the inventory
     * @param Count The number of inventory items to get. Must be a value between 1 and 200
     * @param After The id of the inventory item from where to start getting inventory items (non inclusive). Set to 0 to start from the first item
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPaginatedPlayerInventory(int PlayerID, int Count, int After, const FLootLockerServerGetPlayerInventoryResponseDelegate& OnCompletedRequest);
    
    /**
     * Get the specified player's default character's loadout
     *
     * @param PlayerID The ID of the player for whom to get the loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPlayerLoadout(int PlayerID, const FLootLockerServerGetPlayerLoadoutResponseDelegate& OnCompletedRequest);
    
    /**
     * Equip an asset instance to the specified player's default character's loadout using an asset id which will equip that asset's default variation
     * If the request is successfull, the returned list contains the full loadout
     *
     * @param PlayerID The ID of the player for whom to equip the asset
     * @param AssetID The ID of the asset to equip to the specified player's loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString EquipAssetToPlayerLoadoutByAssetId(int PlayerID, int AssetID, const FLootLockerServerEquipAssetToPlayerLoadoutResponseDelegate& OnCompletedRequest);
    
    /**
     * Equip the specified asset instance to the specified player's default character's loadout
     * If the request is successfull, the returned list contains the full loadout
     *
     * @param PlayerID The ID of the player for whom to equip the asset
     * @param AssetInstanceID The Instance ID of the asset to equip to the specified player's loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString EquipAssetToPlayerLoadoutByAssetInstanceId(int PlayerID, int AssetInstanceID, const FLootLockerServerEquipAssetToPlayerLoadoutResponseDelegate& OnCompletedRequest);
    
    /**
     * Equip an asset instance to the specified player's default character's loadout by specifiying an asset id and which variation id of the asset to equip
     * If the request is successfull, the returned list contains the full loadout
     *
     * @param PlayerID The ID of the player for whom to equip the asset
     * @param AssetID The ID of the asset to equip to the specified player's loadout
     * @param AssetVariationID The ID of the variation of the specified asset to equip to the specified player's loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString EquipAssetToPlayerLoadoutByAssetIdAndAssetVariationId(int PlayerID, int AssetID, int AssetVariationID, const FLootLockerServerEquipAssetToPlayerLoadoutResponseDelegate& OnCompletedRequest);
    
    /**
     * Equip an asset instance to the specified player's default character's loadout by specyfiying an asset id and which rental option id of the asset to equip
     * If the request is successfull, the returned list contains the full loadout
     *
     * @param PlayerID The ID of the player for whom to equip the asset
     * @param AssetID The ID of the asset to equip to the specified player's loadout
     * @param RentalOptionID The ID of the rental option of the specified asset to equip to the specified player's loadout
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString EquipAssetToPlayerLoadoutByAssetIdAndRentalOptionId(int PlayerID, int AssetID, int RentalOptionID, const FLootLockerServerEquipAssetToPlayerLoadoutResponseDelegate& OnCompletedRequest);
    
    /**
     * Unequip an asset instance from the specified player's default character's loadout
     * If the request is successfull, the returned list contains the full loadout
     *
     * @param PlayerID The ID of the player for whom to unequip the asset
     * @param InstanceID The Instance ID of the asset in the specified player's loadout to unequip
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString UnequipAssetFromPlayerLoadout(int PlayerID, int InstanceID, const FLootLockerServerUnequipAssetFromPlayerLoadoutResponseDelegate& OnCompletedRequest);
    
    /**
     * Add the specified asset to the specified player's inventory (grant the asset) using an asset id which will equip that asset's default variation
     * If the request is successfull, the returned list contains all assets that were granted to the player
     *
     * @param PlayerID The ID of the player for whom to add the asset
     * @param AssetID The ID of the asset to add to the specified player's inventory
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString AddAssetToPlayerInventoryByAssetID(int PlayerID, int AssetID, const FLootLockerServerAddAssetToPlayerInventoryResponseDelegate& OnCompletedRequest);
    
    /**
     * Add the specified asset to the specified player's inventory (grant the asset) by specifiying an asset id and which variation id of the asset to equip
     * If the request is successfull, the returned list contains all assets that were granted to the player
     *
     * @param PlayerID The ID of the player for whom to add the asset
     * @param AssetID The ID of the asset to add to the specified player's inventory
     * @param VariationID The ID of the specific variation of the specified asset to add to the specified player's inventory
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString AddAssetToPlayerInventoryByAssetIDAndVariationID(int PlayerID, int AssetID, int VariationID, const FLootLockerServerAddAssetToPlayerInventoryResponseDelegate& OnCompletedRequest);
    
    /**
     * Add the specified asset to the specified player's inventory (grant the asset) by specyfiying an asset id and which rental option id of the asset to equip
     * If the request is successfull, the returned list contains all assets that were granted to the player
     *
     * @param PlayerID The ID of the player for whom to add the asset
     * @param AssetID The ID of the asset to add to the specified player's inventory
     * @param RentalOptionID The ID of the specific rental option of the specified asset to add to the specified player's inventory
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString AddAssetToPlayerInventoryByAssetIDAndRentalOptionID(int PlayerID, int AssetID, int RentalOptionID, const FLootLockerServerAddAssetToPlayerInventoryResponseDelegate& OnCompletedRequest);
    
    /**
     * Bulk add (grant) and/or remove assets to/from the specified player's inventory
     * Add assets by supplying a list of asset id's for which the default variation will be used
     * If the request is successfull, the return will contain two lists; one specifying the id's of all the assets that were removed, one specifying all added assets
     *
     * @param PlayerID The ID of the player for whom to alter the inventory
     * @param AssetsToAdd A list of assets to add to the specified player's inventory
     * @param AssetsToRemove A list of asset instance id's of assets to remove from the specified player's inventory
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString AlterPlayerInventoryAddAssetsByAssetID(int PlayerID, const TArray<FLootLockerServerAssetByAssetIdRequest>& AssetsToAdd, const TArray<int> AssetsToRemove, const FLootLockerServerAlterPlayerInventoryResponseDelegate& OnCompletedRequest);
    
    /**
     * Bulk add (grant) and/or remove assets to/from the specified player's inventory
     * Add assets by supplying a list of asset ids and variation ids of those assets to use
     * If the request is successfull, the return will contain two lists; one specifying the id's of all the assets that were removed, one specifying all added assets
     *
     * @param PlayerID The ID of the player for whom to alter the inventory
     * @param AssetsToAdd A list of assets to add to the specified player's inventory
     * @param AssetsToRemove A list of asset instance id's of assets to remove from the specified player's inventory
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString AlterPlayerInventoryAddAssetsByAssetIDAndVariationID(int PlayerID, const TArray<FLootLockerServerAssetByAssetIdAndVariationIdRequest>& AssetsToAdd, const TArray<int> AssetsToRemove, const FLootLockerServerAlterPlayerInventoryResponseDelegate& OnCompletedRequest);
    
    /**
     * Bulk add (grant) and/or remove assets to/from the specified player's inventory
     * Add assets by supplying a list of asset ids and rental option ids of those assets to use
     * If the request is successfull, the return will contain two lists; one specifying the id's of all the assets that were removed, one specifying all added assets
     *
     * @param PlayerID The ID of the player for whom to alter the inventory
     * @param AssetsToAdd A list of assets to add to the specified player's inventory
     * @param AssetsToRemove A list of asset instance id's of assets to remove from the specified player's inventory
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString AlterPlayerInventoryAddAssetsByAssetIDAndRentalOptionID(int PlayerID, const TArray<FLootLockerServerAssetByAssetIdAndRentalOptionIdRequest>& AssetsToAdd, const TArray<int> AssetsToRemove, const FLootLockerServerAlterPlayerInventoryResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Items
    //==================================================
    /// @addtogroup Items
    /// @{
    ///
    /// These methods operate on items and item templates. They are unrelated to the asset-based
    /// inventory API above (GetPlayerInventory, GetUniversalInventory, ...), which deals with
    /// assets and asset instances. The two share a URL prefix but are separate systems.

    /**
     * List the specified player's items
     *
     * @param PlayerID The ID of the player for whom to list items
     * @param Page The page of results to fetch. Set to 0 to omit the parameter
     * @param PerPage The number of results per page. Set to 0 to omit the parameter
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ListPlayerInventoryItems(int PlayerID, int Page, int PerPage, const FLootLockerServerListPlayerInventoryItemsResponseDelegate& OnCompletedRequest);

    /**
     * Get a specified player item
     *
     * @param PlayerID The ID of the player for whom to get the item
     * @param InventoryId The unique identifier (ULID) of the inventory item instance to get
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPlayerInventoryItem(int PlayerID, const FString& InventoryId, const FLootLockerServerGetPlayerInventoryItemResponseDelegate& OnCompletedRequest);

    /**
     * Delete a specified player item
     *
     * @param PlayerID The ID of the player for whom to delete the item
     * @param InventoryId The unique identifier (ULID) of the inventory item instance to delete
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString DeletePlayerInventoryItem(int PlayerID, const FString& InventoryId, const FLootLockerServerDeletePlayerInventoryItemResponseDelegate& OnCompletedRequest);

    /**
     * Grant an item to the specified player
     *
     * @param PlayerID The ID of the player for whom to grant the item
     * @param Request The grant request containing the item template id, count and source
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GrantItemToPlayerInventory(int PlayerID, const FLootLockerServerGrantItemRequest& Request, const FLootLockerServerGrantItemResponseDelegate& OnCompletedRequest);

    /**
     * Split a specified player item stack
     *
     * @param PlayerID The ID of the player for whom to split the item stack
     * @param InventoryId The unique identifier (ULID) of the inventory item instance to split
     * @param Request The split request containing the number of items to move into the new stack
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SplitPlayerInventoryItemStack(int PlayerID, const FString& InventoryId, const FLootLockerServerSplitInventoryItemRequest& Request, const FLootLockerServerSplitPlayerInventoryItemStackResponseDelegate& OnCompletedRequest);

    /**
     * Merge two player item stacks
     *
     * @param PlayerID The ID of the player for whom to merge the item stacks
     * @param Request The merge request containing the source and target inventory item instance ids
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString MergePlayerInventoryItemStacks(int PlayerID, const FLootLockerServerMergeInventoryItemsRequest& Request, const FLootLockerServerMergePlayerInventoryItemStacksResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Assets
    //==================================================
    /// @addtogroup Assets
    /// @{

    /**
     * List all the assets from this game
     * Note that this is a paginated call and it will likely require multiple calls to LootLocker with a parameter for every call except the first to step forward in the results.
     * Up to 200 (the default limit is 50 though) assets are returned at a time, and to fetch the next page you have to use the largest ID you've gotten returned in the previous response
     *
     * @param OnCompletedRequest Delegate for handling the server response
     * @param IncludeUGC Optional: Include user generated assets
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetAssets(const FLootLockerServerGetAssetsResponseDelegate& OnCompletedRequest, bool IncludeUGC = false);

    /**
     * List a set of assets from this game according to the supplied pagination options
     * Note that this is a paginated call and it will likely require multiple calls to LootLocker with a parameter for every call except the first to step forward in the results.
     * Up to 200 (the default limit is 50 though) assets are returned at a time, and to fetch the next page you have to use the largest ID you've gotten returned in the previous response
     *
     * @param Count The number of assets to get. Must be a value between 1 and 200
     * @param After The id of the asset from where to start getting assets (non inclusive). Set to 0 to start from the first item
     * @param OnCompletedRequest Delegate for handling the server response
     * @param IncludeUGC Optional: Include user generated assets
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPaginatedAssets(int Count, int After, const FLootLockerServerGetAssetsResponseDelegate& OnCompletedRequest, bool IncludeUGC = false);

    /**
     * Get all assets for a context.
     *
     * @param Count The number of assets to get. Must be a value between 1 and 200
     * @param After The id of the asset from where to start getting assets (non inclusive). Set to 0 to start from the first item
     * @param Context The context id to filter by
     * @param OnCompletedRequest Delegate for handling the server response
     * @param IncludeUGC Optional: Include user generated assets
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetAssetsByContext(int Count, int After, int Context, const FLootLockerServerGetAssetsResponseDelegate& OnCompletedRequest, bool IncludeUGC = false);

    /// @}

    //==================================================
    // Asset Instances
    //==================================================
    /// @addtogroup AssetInstance
    /// @{

    /**
     * Get a list of key value pairs from the specified asset instance
     *
     * @param PlayerID The player ID of the player that this player asset instance belongs to
     * @param AssetInstanceID The id of the asset instance on this player for which to complete the operation
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetKeyValuePairsFromAssetInstance(int PlayerID, int AssetInstanceID, const FLootLockerServerAssetInstanceKeyValuePairsListResponseDelegate& OnCompletedRequest);

    /**
     * Get a single Key Value Pair from the specified asset instance by key value pair id
     *
     * @param PlayerID The player ID of the player that this player asset instance belongs to
     * @param AssetInstanceID The ID of the asset instance on this player for which to complete the operation
     * @param KeyValuePairID The ID of the specific key value pair to get
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetAssetInstanceKeyValuePairFromAssetInstanceById(int PlayerID, int AssetInstanceID, int KeyValuePairID, const FLootLockerServerAssetInstanceKeyValuePairItemResponseDelegate& OnCompletedRequest);

    /**
     * Create a key value pair on the specified asset instance
     *
     * @param PlayerID The player ID of the player that this player asset instance belongs to
     * @param AssetInstanceID The id of the asset instance on this player for which to complete the operation
     * @param Key The key to add
     * @param Value The value to set for the added key
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString AddKeyValuePairToAssetInstance(int PlayerID, int AssetInstanceID, const FString Key, FString Value, const FLootLockerServerAssetInstanceKeyValuePairsListResponseDelegate& OnCompletedRequest);

    /**
     * Create or update a list of key value pairs on the specified asset instance
     *
     * @param PlayerID The player ID of the player that this player asset instance belongs to
     * @param AssetInstanceID The id of the asset instance on this player for which to complete the operation
     * @param KeyValuePairs A list of key value pairs to update
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString UpdateKeyValuePairsOnAssetInstance(int PlayerID, int AssetInstanceID, TArray<FLootLockerServerAssetStorageKeyValueSet> KeyValuePairs, const FLootLockerServerAssetInstanceKeyValuePairsListResponseDelegate& OnCompletedRequest);

    /**
     * Update a single key value pair on the specified asset instance by key value pair id
     *
     * @param PlayerID The player ID of the player that this player asset instance belongs to
     * @param AssetInstanceID The id of the asset instance on this player for which to complete the operation
     * @param KeyValuePairID The ID of the specific key value pair to update
     * @param Key The key to set for the key value pair
     * @param Value The value to set for the updated key
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString UpdateKeyValuePairOnAssetInstanceById(int PlayerID, int AssetInstanceID, int KeyValuePairID, const FString Key, FString Value, const FLootLockerServerAssetInstanceKeyValuePairItemResponseDelegate& OnCompletedRequest);

    /**
     * Delete a key value pair from the specified asset instance by key value pair id
     *
     * @param PlayerID The player ID of the player that this player asset instance belongs to
     * @param AssetInstanceID The id of the asset instance on this player for which to complete the operation
     * @param KeyValuePairID The ID of the specific key value pair to delete
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString DeleteKeyValuePairFromAssetInstanceById(int PlayerID, int AssetInstanceID, int KeyValuePairID, const FLootLockerServerAssetInstanceKeyValuePairsListResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Drop Tables
    //==================================================
    /// @addtogroup DropTables
    /// @{
    
    /**
     * Use this method to compute and lock the specified drop table item from the specified player's inventory
     *
     * @param PlayerID The id of the player for whom to compute and lock the drop table
     * @param DropTableID The id of the drop table item to compute and lock
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ComputeAndLockDropTable(int PlayerID, int DropTableID, const FLootLockerServerComputeAndLockDropTableResponseDelegate& OnCompletedRequest);
    
    /**
     * Use this method to compute and lock the specified drop table item from the specified player's inventory, but only use items with the specified tag
     *
     * @param PlayerID The id of the player for whom to compute and lock the drop table
     * @param DropTableID The id of the drop table item to compute and lock
     * @param Tag Which tag to limit drop table computation to
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ComputeAndLockDropTableForTag(int PlayerID, int DropTableID, const FString& Tag, const FLootLockerServerComputeAndLockDropTableResponseDelegate& OnCompletedRequest);
    
    /**
     * Use this method to compute and lock the specified drop table item from the specified player's inventory and include the full asset information in the response
     *
     * @param PlayerID The id of the player for whom to compute and lock the drop table
     * @param DropTableID The id of the drop table item to compute and lock
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ComputeAndLockDropTableWithAssetInformation(int PlayerID, int DropTableID, const FLootLockerServerComputeAndLockDropTableResponseDelegate& OnCompletedRequest);
    
    /**
     * Use this method to compute and lock the specified drop table item from the specified player's inventory, but only use items with the specified tag and include the full asset information in the response
     *
     * @param PlayerID The id of the player for whom to compute and lock the drop table
     * @param DropTableID The id of the drop table item to compute and lock
     * @param Tag Which tag to limit drop table computation to
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ComputeAndLockDropTableForTagWithAssetInformation(int PlayerID, int DropTableID, const FString& Tag, const FLootLockerServerComputeAndLockDropTableResponseDelegate& OnCompletedRequest);

    /**
     * Pick drop table items from the specified drop table and player
     *
     * @param PlayerID The id of the player for whom the drop table applies
     * @param DropTableID The id of the drop table from which to pick items
     * @param DropTableItemIDsToPick A list of drop table item ids to pick
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString PickDropsFromDropTable(int PlayerID, int DropTableID, TArray<int> DropTableItemIDsToPick, const FLootLockerServerPickFromDropTableResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Friends
    //==================================================
    /// @addtogroup Friends
    /// @{

    /**
     * List friends for the specified player
     *
     * @param PlayerULID The ULID of the player for whom to list friends
     * @param Page The page number to retrieve. Each page contains 'PerPage' number of items.
     * @param PerPage The number of items to retrieve per page.
     * @param OnCompletedRequest Delegate for handling the the server response.
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ListFriendsForPlayer(const FString& PlayerULID, int Page, int PerPage, const FLootLockerServerListFriendsResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Connected Accounts
    //==================================================
    /// @addtogroup ConnectedAccounts
    /// @{

    /**
     * List connected accounts for multiple players (up to 25)
     * You can provide player ULIDs, legacy player IDs, or both
     *
     * @param PlayerULIDs List of Player ULIDs
     * @param LegacyPlayerIDs List of legacy integer Player IDs
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ListConnectedAccounts(const TArray<FString>& PlayerULIDs, const TArray<int>& LegacyPlayerIDs, const FLootLockerServerListConnectedAccountsResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Player
    //==================================================
    /// @addtogroup Player
    /// @{

    /**
     * Lookup a number of player names from the player's id
     *
     * @param IdsToLookUp A list of ids to lookup also specyfying for each id which type of id it is
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString LookupPlayerNames(TArray<FLootLockerServerPlayerNameLookupPair> IdsToLookUp, const FLootLockerServerPlayerNameLookupResponseDelegate& OnCompletedRequest);

    /**
     * Lookup players by their game session tokens
     * Use this to verify in the server that the client player is who they say they are
     *
     * @param GameSessionTokensToLookUp A list of game session tokens to lookup
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPlayerInfoFromGameSessionToken(TArray<FString> GameSessionTokensToLookUp, const FLootLockerServerGetPlayerInfoFromGameSessionTokenResponseDelegate& OnCompletedRequest);

    /**
     * Creates a player in LootLocker for the platform player. This works by creating an unverified session for a player with the platform and identifier from the input. 
     * No verification is performed by LootLocker. If a player already exists, the player integer ID and ULID will be returned. If a player doesn't exist yet, one will be created before returning the same integer ID and ULID.
     * If the player identifier isn't normally sent in the Game API session endpoint, you should ensure that you resolve it correctly from the original platform (eg steam) before calling this endpoint.
     *
     * @param Platform The platform of the player you want to create (e.g. "Steam", "Xbox", or "Guest")
     * @param PlatformPlayerIdentifier The unique identifier for the player on the specified platform (e.g. a SteamID)
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString CreatePlayer(ELootLockerServerCreatePlayerPlatforms Platform, const FString& PlatformPlayerIdentifier, const FLootLockerServerCreatePlayerResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Player Files
    //==================================================
    /// @addtogroup PlayerFiles
    /// @{

    /**
     * List files currently associated with the specified player
     *
     * @param PlayerID ID of the player for whom to list files
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ListFilesForPlayer(int PlayerID, const FLootLockerServerPlayerFileListResponseDelegate& OnCompletedRequest);

    /**
     * Get the specified file currently associated with the specified player
     *
     * @param PlayerID ID of the player for whom to get the specified file
     * @param FileID ID of the file to get
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetFileForPlayerByID(int PlayerID, int FileID, const FLootLockerServerSinglePlayerFileResponseDelegate& OnCompletedRequest);

    /**
     * Delete the specified file currently associated with the specified player
     * The response will be empty unless there's an error
     *
     * @param PlayerID ID of the player for whom to delete the specified file
     * @param FileID ID of the file to delete
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString DeleteFileForPlayerByID(int PlayerID, int FileID, const FLootLockerServerPlayerFileDeleteResponseDelegate& OnCompletedRequest);

    /**
     * Upload the specified file to the specified player
     * Each file can be a maximum of 5MB and each player can have a maximum of 50 files
     *
     * @param PlayerID ID of the player for whom to upload the specified file
     * @param FilePath The path on disk to the file you want to upload
     * @param Purpose A tag specifying the purpose of this file
     * @param IsPublic Whether this file is publically available (accessible for other players)
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString UploadFileForPlayer(int PlayerID, FString FilePath, FString Purpose, bool IsPublic, const FLootLockerServerSinglePlayerFileResponseDelegate& OnCompletedRequest);

    /**
     * Upload the specified file to the specified player, using a key for upsert behavior
     * Each file can be a maximum of 5MB and each player can have a maximum of 50 files
     *
     * @param PlayerID ID of the player for whom to upload the specified file
     * @param FilePath The path on disk to the file you want to upload
     * @param Purpose A tag specifying the purpose of this file
     * @param IsPublic Whether this file is publically available (accessible for other players)
     * @param Key The key for upsert behavior. If a file with this key already exists, it will be updated.
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString UploadFileForPlayerByKey(int PlayerID, FString FilePath, FString Purpose, bool IsPublic, FString Key, const FLootLockerServerSinglePlayerFileResponseDelegate& OnCompletedRequest);

    /**
     * Upload the supplied raw data as a file to the specified player
     * Each file can be a maximum of 5MB and each player can have a maximum of 50 files
     *
     * @param PlayerID ID of the player for whom to upload the specified file
     * @param RawData The raw data to upload to a player file
     * @param FileName The name to set for the file
     * @param Purpose A tag specifying the purpose of this file
     * @param IsPublic Whether this file is publically available (accessible for other players)
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString UploadRawDataToPlayerFile(int PlayerID, TArray<uint8> RawData, const FString& FileName, FString Purpose, bool IsPublic, const FLootLockerServerSinglePlayerFileResponseDelegate& OnCompletedRequest);

    /**
     * Upload the supplied raw data as a file to the specified player, using a key for upsert behavior
     * Each file can be a maximum of 5MB and each player can have a maximum of 50 files
     *
     * @param PlayerID ID of the player for whom to upload the specified file
     * @param RawData The raw data to upload to a player file
     * @param FileName The name to set for the file
     * @param Purpose A tag specifying the purpose of this file
     * @param IsPublic Whether this file is publically available (accessible for other players)
     * @param Key The key for upsert behavior. If a file with this key already exists, it will be updated.
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString UploadRawDataToPlayerFileByKey(int PlayerID, TArray<uint8> RawData, const FString& FileName, FString Purpose, bool IsPublic, FString Key, const FLootLockerServerSinglePlayerFileResponseDelegate& OnCompletedRequest);

    /**
     * Update the specified file for the specified player with the supplied file content
     *
     * @param PlayerID ID of the player for whom to update the specified file
     * @param FileID ID of the file to update
     * @param FilePath The path on disk to the file you want to update the specified file with
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString UpdateFileForPlayer(int PlayerID, int FileID, FString FilePath, const FLootLockerServerSinglePlayerFileResponseDelegate& OnCompletedRequest);

    /**
     * Update the specified file for the specified player with the supplied raw data
     *
     * @param PlayerID ID of the player for whom to update the specified file
     * @param FileID ID of the file to update
     * @param RawData The raw data to update the specified file with
     * @param FileName The name to set for the file
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString UpdatePlayerFileWithRawData(int PlayerID, int FileID, TArray<uint8> RawData, const FString& FileName, const FLootLockerServerSinglePlayerFileResponseDelegate& OnCompletedRequest);

    /**
     * List all revisions for a player file
     *
     * @param PlayerID ID of the player
     * @param FileID ID of the file
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ListFileRevisionsForPlayer(int PlayerID, int FileID, const FLootLockerServerPlayerFileRevisionsListResponseDelegate& OnCompletedRequest);

    /**
     * Get a specific revision of a player file by its revision ULID
     *
     * @param PlayerID ID of the player
     * @param FileID ID of the file
     * @param RevisionID The ULID of the revision to retrieve
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetFileRevisionForPlayerByID(int PlayerID, int FileID, const FString& RevisionID, const FLootLockerServerPlayerFileContentResponseDelegate& OnCompletedRequest);

    /**
     * Promote a specific revision to be the current (active) revision of a player file
     *
     * @param PlayerID ID of the player
     * @param FileID ID of the file
     * @param RevisionID The ULID of the revision to promote
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString PromoteFileRevisionForPlayer(int PlayerID, int FileID, const FString& RevisionID, const FLootLockerServerPlayerFilePromoteResponseDelegate& OnCompletedRequest);

    /**
     * Get a player file by its key (upsert key)
     *
     * @param PlayerID ID of the player
     * @param Key The key of the file
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetFileByKeyForPlayer(int PlayerID, const FString& Key, const FLootLockerServerSinglePlayerFileResponseDelegate& OnCompletedRequest);

    /**
     * List all revisions for a player file identified by its key
     *
     * @param PlayerID ID of the player
     * @param Key The key of the file
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ListFileRevisionsByKeyForPlayer(int PlayerID, const FString& Key, const FLootLockerServerPlayerFileRevisionsListResponseDelegate& OnCompletedRequest);

    /**
     * Get a specific revision of a player file by its key and revision ULID
     *
     * @param PlayerID ID of the player
     * @param Key The key of the file
     * @param RevisionID The ULID of the revision to retrieve
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetFileRevisionByKeyForPlayer(int PlayerID, const FString& Key, const FString& RevisionID, const FLootLockerServerPlayerFileContentResponseDelegate& OnCompletedRequest);

    /**
     * Promote a specific revision to be the current (active) revision of a player file identified by its key
     *
     * @param PlayerID ID of the player
     * @param Key The key of the file
     * @param RevisionID The ULID of the revision to promote
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString PromoteFileRevisionByKeyForPlayer(int PlayerID, const FString& Key, const FString& RevisionID, const FLootLockerServerPlayerFilePromoteResponseDelegate& OnCompletedRequest);

    /**
     * Delete a player file by its key
     *
     * @param PlayerID ID of the player
     * @param Key The key of the file to delete
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString DeleteFileByKeyForPlayer(int PlayerID, const FString& Key, const FLootLockerServerPlayerFileDeleteResponseDelegate& OnCompletedRequest);

    /**
     * Mints a short-lived signed download URL for a file the player owns.
     *
     * This is the only way to obtain a link for a gated file - one whose listing reports
     * Requires_download_link as true, which is how a private file reward is granted. The endpoint
     * is not restricted to gated files: any file the player owns can be minted, so you can always
     * ask for a fresh link instead of caching one.
     *
     * The link lives for 60 seconds and is a bearer credential: anyone holding it can download until
     * it expires. Re-mint rather than cache or forward it. The link is not single-use.
     *
     * @param PlayerID ID of the player the file belongs to
     * @param FileID ID of the file to mint a download link for
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString CreateFileDownloadLinkForPlayer(int PlayerID, int FileID, const FLootLockerServerSinglePlayerFileResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Game Progressions
    //==================================================
    /// @addtogroup Progressions
    /// @{

    /**
     * Get a list of progressions for the game
     * The list will contain the first 20 items, if you want to get more items or not list items from somewhere else than the beginning; use GetPaginatedProgressions
     *
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetProgressions(const FLootLockerServerGameProgressionListResponseDelegate& OnCompletedRequest);

    /**
     * Get a list of progressions for the game using pagination settings
     *
     * @param Count The number of progressions to get. Must be a value between 1 and 100
     * @param After The id of the progression from where to start getting progressions (non inclusive). Set to "" to start from the first item
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPaginatedProgressions(int32 Count, const FString& After, const FLootLockerServerGameProgressionListResponseDelegate& OnCompletedRequest);

    /**
     * Get the specified progression
     *
     * @param ProgressionKey The key of the progression you want to get
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetProgressionByKey(const FString& ProgressionKey, const FLootLockerServerSingleGameProgressionResponseDelegate& OnCompletedRequest);

    /**
     * Get a list of tiers for the specified progression
     * The list will contain the first 20 items, if you want to get more items or not list items from somewhere else than the beginning; use GetPaginatedTiersForProgression
     *
     * @param ProgressionKey The key of the progression for which you want to get the tiers
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetTiersForProgression(const FString& ProgressionKey, const FLootLockerServerProgressionTiersResponseDelegate& OnCompletedRequest);

    /**
     * Get a list of tiers for the specified progression using pagination settings
     *
     * @param ProgressionKey The key of the progression for which you want to get the tiers
     * @param Count The number of progressions to get. Must be a value between 1 and 100
     * @param After The tier step (non inclusive) to start getting tiers from. Set to 0 to start from the first item
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPaginatedTiersForProgression(const FString& ProgressionKey, int32 Count, int32 After, const FLootLockerServerProgressionTiersResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Player Progressions
    //==================================================
    /// @addtogroup PlayerProgressions
    /// @{

    /**
     * Get a list of progressions for the specified player
     * The list will contain the first 20 items, if you want to get more items or not list items from somewhere else than the beginning; use GetPaginatedProgressionsForPlayer
     *
     * @param PlayerID ID of the player for whom to get progressions
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetProgressionsForPlayer(int PlayerID, const FLootLockerServerPlayerProgressionListResponseDelegate& OnCompletedRequest);

    /**
     * Get a list of progressions for the specified player
     *
     * @param PlayerID ID of the player for whom to get progressions
     * @param Count The number of progressions to get. Must be a value between 1 and 100
     * @param After The id of the progression from where to start getting progressions (non inclusive). Set to "" to start from the first item
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPaginatedProgressionsForPlayer(int PlayerID, int32 Count, const FString& After, const FLootLockerServerPlayerProgressionListResponseDelegate& OnCompletedRequest);

    /**
     * Get a specific progression for the specified player
     *
     * @param PlayerID ID of the player for whom to get the specified progression
     * @param ProgressionKey Key of the progression to get
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetProgressionForPlayerByKey(int PlayerID, const FString& ProgressionKey, const FLootLockerServerSinglePlayerProgressionResponseDelegate& OnCompletedRequest);

    /**
     * Add points to the specified progression for the specified player
     *
     * @param PlayerID ID of the player for whom to add points to the specified progression
     * @param ProgressionKey Key of the progression to add points to for the specified player
     * @param Amount The number of points to add to the specified progression (only positive integers allowed)
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString AddPointsToProgressionForPlayer(int PlayerID, const FString& ProgressionKey, int32 Amount, const FLootLockerServerSinglePlayerProgressionWithRewardsResponseDelegate& OnCompletedRequest);

    /**
     * Subtract points from the specified progression for the specified player
     *
     * @param PlayerID ID of the player for whom to subtract points from the specified progression
     * @param ProgressionKey Key of the progression to subtract points from for the specified player
     * @param Amount The number of points to subtract from the specified progression (only positive integers allowed)
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SubtractPointsFromProgressionForPlayer(int PlayerID, const FString& ProgressionKey, int32 Amount, const FLootLockerServerSinglePlayerProgressionWithRewardsResponseDelegate& OnCompletedRequest);

    /**
     * Reset the specified progression for the specified player
     *
     * @param PlayerID ID of the player for whom to reset the specified progression
     * @param ProgressionKey Key of the progression to reset for the specified player
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ResetProgressionForPlayer(int PlayerID, const FString& ProgressionKey, const FLootLockerServerSinglePlayerProgressionWithRewardsResponseDelegate& OnCompletedRequest);

    /**
     * Delete the specified progression for the specified player
     *
     * @param PlayerID ID of the player for whom to delete the specified progression
     * @param ProgressionKey Key of the progression to delete for the specified player
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString DeleteProgressionForPlayer(int PlayerID, const FString& ProgressionKey, const FLootLockerServerDeletePlayerProgressionResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Character Progressions
    //==================================================
    /// @addtogroup CharacterProgressions
    /// @{

    /**
     * Get a list of progressions for the specified player and character
     * The list will contain the first 20 items, if you want to get more items or not list items from somewhere else than the beginning; use GetPaginatedProgressionsForCharacter
     *
     * @param PlayerID ID of the player the specified character belongs to
     * @param CharacterID ID of the character for which to get progressions
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetProgressionsForCharacter(int PlayerID, int CharacterID, const FLootLockerServerCharacterProgressionListResponseDelegate& OnCompletedRequest);

    /**
     * Get a list of progressions for the specified player and character
     *
     * @param PlayerID ID of the player the specified character belongs to
     * @param CharacterID ID of the character for which to get progressions
     * @param Count The number of progressions to get. Must be a value between 1 and 100
     * @param After The id of the progression from where to start getting progressions (non inclusive). Set to "" to start from the first item
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetPaginatedProgressionsForCharacter(int PlayerID, int CharacterID, int32 Count, const FString& After, const FLootLockerServerCharacterProgressionListResponseDelegate& OnCompletedRequest);

    /**
     * Get a specific progression for the specified player and character
     *
     * @param PlayerID ID of the player the specified character belongs to
     * @param CharacterID ID of the character for which to get the specified progression
     * @param ProgressionKey Key of the progression to get
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetProgressionForCharacterByKey(int PlayerID, int CharacterID, const FString& ProgressionKey, const FLootLockerServerSingleCharacterProgressionResponseDelegate& OnCompletedRequest);

    /**
     * Add points to the specified progression for the specified player and character
     *
     * @param PlayerID ID of the player the specified character belongs to
     * @param CharacterID ID of the character for which to add points to the specified progression
     * @param ProgressionKey Key of the progression to add points to for the specified player and character
     * @param Amount The number of points to add to the specified progression (only positive integers allowed)
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString AddPointsToProgressionForCharacter(int PlayerID, int CharacterID, const FString& ProgressionKey, int32 Amount, const FLootLockerServerSingleCharacterProgressionWithRewardsResponseDelegate& OnCompletedRequest);

    /**
     * Subtract points from the specified progression for the specified player and character
     *
     * @param PlayerID ID of the player the specified character belongs to
     * @param CharacterID ID of the character for which to subtract points from the specified progression
     * @param ProgressionKey Key of the progression to subtract points from for the specified player and character
     * @param Amount The number of points to subtract from the specified progression (only positive integers allowed)
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SubtractPointsFromProgressionForCharacter(int PlayerID, int CharacterID, const FString& ProgressionKey, int32 Amount, const FLootLockerServerSingleCharacterProgressionWithRewardsResponseDelegate& OnCompletedRequest);

    /**
     * Reset the specified progression for the specified player and character
     *
     * @param PlayerID ID of the player the specified character belongs to
     * @param CharacterID ID of the character for which to reset the specified progression
     * @param ProgressionKey Key of the progression to reset for the specified player and character
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ResetProgressionForCharacter(int PlayerID, int CharacterID, const FString& ProgressionKey, const FLootLockerServerSingleCharacterProgressionWithRewardsResponseDelegate& OnCompletedRequest);

    /**
     * Delete the specified progression for the specified player and character
     *
     * @param PlayerID ID of the player the specified character belongs to
     * @param CharacterID ID of the character for which to delete the specified progression
     * @param ProgressionKey Key of the progression to delete for the specified player and character
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString DeleteProgressionForCharacter(int PlayerID, int CharacterID, const FString& ProgressionKey, const FLootLockerServerDeleteCharacterProgressionResponseDelegate& OnCompletedRequest);


    /// @}

    //==================================================
    // Instance Progressions
    //==================================================
    /// @addtogroup AssetInstanceProgressions
    /// @{

    /**
    * Get a list of progressions for the specified instance
    * The list will contain the first 20 items, if you want to get more items or not list items from somewhere else than the beginning; use GetPaginatedProgressionsForCharacter
 *
    * @param AssetInstanceId ID of the instance the specified progression belongs to
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString GetProgressionForAssetInstance(int PlayerId, int AssetInstanceId, const FLootLockerServerInstanceProgressionListResponseDelegate& OnCompletedRequest);

    /**
    * Get a list of progressions for the specified instance
 *
    * @param AssetInstanceId ID of the instance the specified progression belongs to
    * @param Count The number of progressions to get. Must be a value between 1 and 100
    * @param After The id of the progression from where to start getting progressions (non inclusive). Set to "" to start from the first item
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString GetPaginatedProgressionForAssetInstance(int PlayerId, int AssetInstanceId, int32 Count, const FString& After, const FLootLockerServerInstanceProgressionListResponseDelegate& OnCompletedRequest);

    /**
    * Get a specific progression for the specified instance
 *
    * @param AssetInstanceId ID of the instance the specified progression belongs to
    * @param ProgressionKey Key of the progression to get
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString GetProgressionByKeyForAssetInstance(int PlayerId, int AssetInstanceId, const FString& ProgressionKey, const FLootLockerServerSingleInstanceProgressionResponseDelegate& OnCompletedRequest);

    /**
    * Add points to the specified progression for the specified instance
 *
    * @param AssetInstanceId ID of the instance the specified progression belongs to
    * @param ProgressionKey Key of the progression to add points to for the specified instance
    * @param Amount The number of points to add to the specified progression (only positive integers allowed)
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString AddPointsToProgressionForAssetInstance(int PlayerId, int AssetInstanceId, const FString& ProgressionKey, int32 Amount, const FLootLockerServerSingleInstanceProgressionWithRewardsResponseDelegate& OnCompletedRequest);

    /**
    * Subtract points from the specified progression for the specified instance
 *
    * @param AssetInstanceId ID of the instance the specified progression belongs to
    * @param ProgressionKey Key of the progression to subtract points from for the specified instance
    * @param Amount The number of points to subtract from the specified progression (only positive integers allowed)
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString SubtractPointsFromProgressionForAssetInstance(int PlayerId, int AssetInstanceId, const FString& ProgressionKey, int32 Amount, const FLootLockerServerSingleInstanceProgressionWithRewardsResponseDelegate& OnCompletedRequest);

    /**
    * Reset the specified progression for the specified instance
 *
    * @param AssetInstanceId ID of the instance the specified progression belongs to
    * @param ProgressionKey Key of the progression to reset for the specified instance
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
   static FString ResetProgressionForAssetInstance(int PlayerId, int AssetInstanceId, const FString& ProgressionKey, const FLootLockerServerSingleInstanceProgressionWithRewardsResponseDelegate& OnCompletedRequest);

    /**
    * Delete the specified progression for the specified instance
 *
    * @param AssetInstanceId ID of the instance the specified progression belongs to
    * @param ProgressionKey Key of the progression to delete for the specified instance
    * @param OnCompletedRequest Delegate for handling the server response
    * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString DeleteProgressionForAssetInstance(int PlayerId, int AssetInstanceId, const FString& ProgressionKey, const FLootLockerServerDeleteInstanceProgressionResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Currencies
    //==================================================
    /// @addtogroup Currency
    /// @{

    /**
     * Get a list of available currencies for the game
     *
     * @param OnCompletedRequest Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ListCurrencies(const FLootLockerServerListCurrenciesResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Catalogs
    //==================================================
    /// @addtogroup Catalogs
    /// @{

    /**
     List catalog items (entries with prices) for the catalog identified by the given key.

     Use Count and After for cursor-based pagination. Pass After = "" and Count = 0 to get the
     first page with the default page size.

     @param CatalogKey The unique key of the catalog to list items for
     @param Count Optional: number of items to return per page (0 = server default, typically 50)
     @param After Optional: cursor from a previous response's Pagination.Next_cursor to get the next page; pass empty string for the first page
     @param OnCompletedRequest Delegate for handling the server response

     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ListCatalogItemsByKey(const FString& CatalogKey, int Count, const FString& After, const FLootLockerServerListCatalogPricesResponseDelegate& OnCompletedRequest);

    /**
     List catalog items by their catalog_listing_ids, with entity details and optionally metadata inlined directly.
     @param CatalogListingIds Array of catalog_listing_id strings to look up (max 100)
     @param IncludeMetadata If true, includes metadata for each entry, filtered by MetadataKeys if provided
     @param MetadataKeys Optional: Specific metadata keys to include. If empty, all metadata is returned.
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request
     */
    static FString ListCatalogItemsById(const TArray<FString>& CatalogListingIds, bool IncludeMetadata, const TArray<FString>& MetadataKeys, const FLootLockerServerListCatalogItemsByIdResponseDelegate& OnCompletedRequest);

    /// @}

    //==================================================
    // Balances
    //==================================================
    /// @addtogroup Balances
    /// @{

    /**
     * Get a list of balances in a specified wallet
     *
     * @param WalletID Unique ID of the wallet to get balances for
     * @param OnComplete Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString ListBalancesInWallet(const FString& WalletID, const FLootLockerServerListBalancesForWalletResponseDelegate& OnComplete);

    /**
     * Get information about a specified wallet
     *
     * @param WalletID Unique ID of the wallet to get information for
     * @param OnComplete Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetWalletByWalletID(const FString& WalletID, const FLootLockerServerGetWalletResponseDelegate& OnComplete);

    /**
     * Get information about a wallet for a specified holder
     *
     * @param HolderULID ULID of the holder of the wallet you want to get information for
     * @param HolderType The type of the holder to get the wallet for
     * @param OnComplete Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString GetWalletByHolderID(const FString& HolderULID, const ELootLockerServerWalletHolderTypes& HolderType, const FLootLockerServerGetWalletResponseDelegate& OnComplete);

    /**
     * Credit (increase) the specified amount of the provided currency to the provided wallet
     *
     * @param WalletID Unique ID of the wallet to credit the given amount of the given currency to
     * @param CurrencyID Unique ID of the currency to credit
     * @param Amount The amount of the given currency to credit to the given wallet
     * @param OnComplete Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString CreditBalanceToWallet(const FString& WalletID, const FString& CurrencyID, const FString& Amount, const FLootLockerServerCreditWalletResponseDelegate& OnComplete);

    /**
     * Debit (decrease) the specified amount of the provided currency to the provided wallet
     *
     * @param WalletID Unique ID of the wallet to debit the given amount of the given currency from
     * @param CurrencyID Unique ID of the currency to debit
     * @param Amount The amount of the given currency to debit from the given wallet
     * @param OnComplete Delegate for handling the server response
     * @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString DebitBalanceToWallet(const FString& WalletID, const FString& CurrencyID, const FString& Amount, const FLootLockerServerDebitWalletResponseDelegate& OnComplete);

    /// @}

    //==================================================
    // Metadata
    //==================================================
    /// @addtogroup Metadata
    /// @{

    /**
    List Metadata for the specified source with default pagination

    @param Source The source type for which to request metadata
    @param SourceID The specific source id for which to request metadata
    @param OnComplete delegate for handling the server response
    @param IgnoreFiles Optional: Base64 values will be set to content_type "application/x-redacted" and the content will be an empty String. Use this to avoid accidentally fetching large data files.
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString ListMetadata(const ELootLockerServerMetadataSources Source, const FString& SourceID, const FLootLockerServerListMetadataResponseDelegate& OnComplete, const bool IgnoreFiles = false);

    /**
    List the requested page of Metadata for the specified source with the specified pagination

    @param Source The source type for which to request metadata
    @param SourceID The specific source id for which to request metadata
    @param Page Used together with PerPage to apply pagination to this request. Page designates which "page" of items to fetch
    @param PerPage Used together with Page to apply pagination to this request.PerPage designates how many items are considered a "page"
    @param OnComplete delegate for handling the server response
    @param IgnoreFiles Optional: Base64 values will be set to content_type "application/x-redacted" and the content will be an empty String. Use this to avoid accidentally fetching large data files.
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString ListMetadata(const ELootLockerServerMetadataSources Source, const FString& SourceID, const int Page, const int PerPage, const FLootLockerServerListMetadataResponseDelegate& OnComplete, const bool IgnoreFiles = false);

    /**
    List Metadata for the specified source that has all of the provided tags, use default pagination

    @param Source The source type for which to request metadata
    @param SourceID The specific source id for which to request metadata
    @param Tags The tags that the requested metadata should have, only metadata matching *all of* the given tags will be returned
    @param OnComplete delegate for handling the server response
    @param IgnoreFiles Optional: Base64 values will be set to content_type "application/x-redacted" and the content will be an empty String. Use this to avoid accidentally fetching large data files.
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString ListMetadataWithTags(const ELootLockerServerMetadataSources Source, const FString& SourceID, const TArray<FString>& Tags, const FLootLockerServerListMetadataResponseDelegate& OnComplete, const bool IgnoreFiles = false);

    /**
    List the requested page of Metadata for the specified source that has all of the provided tags and paginate according to the supplied pagination settings

    @param Source The source type for which to request metadata
    @param SourceID The specific source id for which to request metadata
    @param Tags The tags that the requested metadata should have, only metadata matching *all of* the given tags will be returned
    @param Page Used together with PerPage to apply pagination to this request. Page designates which "page" of items to fetch
    @param PerPage Used together with Page to apply pagination to this request.PerPage designates how many items are considered a "page"
    @param OnComplete delegate for handling the server response
    @param IgnoreFiles Optional: Base64 values will be set to content_type "application/x-redacted" and the content will be an empty String. Use this to avoid accidentally fetching large data files.
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString ListMetadataWithTags(const ELootLockerServerMetadataSources Source, const FString& SourceID, const TArray<FString>& Tags, const int Page, const int PerPage, const FLootLockerServerListMetadataResponseDelegate& OnComplete, const bool IgnoreFiles = false);

    /**
    Get Metadata for the specified source with the given key

    @param Source The source type for which to request metadata
    @param SourceID The specific source id for which to request metadata
    @param Key The key of the metadata to fetch, use this to fetch metadata for a specific key for the specified source.
    @param OnComplete delegate for handling the server response
    @param IgnoreFiles Optional: Base64 values will be set to content_type "application/x-redacted" and the content will be an empty String. Use this to avoid accidentally fetching large data files.
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString GetMetadata(const ELootLockerServerMetadataSources Source, const FString& SourceID, const FString& Key, const FLootLockerServerGetMetadataResponseDelegate& OnComplete, const bool IgnoreFiles = false);

    /**
    Get Metadata for the specified keys on the specified sources

    @param SourcesAndKeysToGet The combination of sources to get keys for, and the keys to get for those sources
    @param OnComplete delegate for handling the server response
    @param IgnoreFiles Optional: Base64 values will be set to content_type "application/x-redacted" and the content will be an empty String. Use this to avoid accidentally fetching large data files.
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString GetMultisourceMetadata(const TArray<FLootLockerServerMetadataSourceAndKeys>& SourcesAndKeysToGet, const FLootLockerServerGetMultisourceMetadataResponseDelegate& OnComplete, const bool IgnoreFiles = false);

    /**
    Set the provided metadata for the specified source

    Note that a subset of the specified operations can fail without the full request failing. Make sure to check the errors array in the response.

    @param Source The source type for which to set metadata
    @param SourceID The specific source id for which to set metadata
    @param MetadataToActionsToPerform List of actions to take during this set operation.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    static FString SetMetadata(const ELootLockerServerMetadataSources Source, const FString& SourceID, const TArray<FLootLockerServerSetMetadataAction>& MetadataToActionsToPerform, const FLootLockerServerSetMetadataResponseDelegate& OnComplete);

	/*
    Get the value as a UStruct of your choice. Returns true if value could be found in which case Output contains the parsed UStruct, returns false if the value field was not present or not parseable.
    @param Entry The entry for which you want to get the UStruct value.
    @param Output The UStruct object that you want to be filled with data if the value was successfully parsed.
    @return True if the value could be parsed as the provided UStruct
     */
    template<typename T>
    static bool TryGetMetadataValueAsUStruct(const FLootLockerServerMetadataEntry& Entry, T& Output)
    {
        TSharedPtr<FJsonObject> jsonObject = MakeShared<FJsonObject>();
        if (!Entry.TryGetValueAsJsonObject(jsonObject))
        {
            return false;
        }
        return FJsonObjectConverter::JsonObjectToUStruct<T>(jsonObject.ToSharedRef(), &Output, 0, 0);
    }

    /*
    Factory method that makes an FLootLockerServerMetadataEntry with a UStruct Value
    @param Entry The key you want for this entry
    @param Tags The tags you want for this entry
    @param Access The access level you want to set for this entry
    @param Value The UStruct object that you to be converted to json and set as the value for this metadata entry
    @return The filled out metadata entry (or empty if it could not be constructed).
     */
    template<typename T>
    static FLootLockerServerMetadataEntry MakeMetadataEntryWithUStructValue(const FString& Key, const TArray<FString>& Tags, const TArray<FString>& Access, const T& Value)
    {
        TSharedPtr<FJsonObject> JsonObject = FJsonObjectConverter::UStructToJsonObject(Value);
        if (!JsonObject.IsValid())
        {
            return FLootLockerServerMetadataEntry();
        }
        FLootLockerServerMetadataEntry Entry = FLootLockerServerMetadataEntry::_INTERNAL_MakeEntryExceptValue(Key, Tags, Access, ELootLockerServerMetadataTypes::Json);
        Entry.SetValueAsJsonObject(*JsonObject);
        return Entry;
    }

    /// @}

    //==================================================
    // Notifications
    //==================================================
    /// @addtogroup Notifications
    /// @{

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayerWithoutContent(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, bool Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, int Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, long long Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, double Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, float Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, const char* Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, const FString& Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, const TSharedPtr<FJsonValue>& Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    template<typename T>
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, const T& Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest)
    {
        TSharedPtr<FJsonObject> JsonObject = FJsonObjectConverter::UStructToJsonObject(Content);
        if (!JsonObject.IsValid())
        {
            FLootLockerServerSendNotificationsResponse ErrorResponse = LootLockerServerResponseFactory::Error<FLootLockerServerSendNotificationsResponse>("Object could not be serialized", LootLockerServerStaticRequestErrorStatusCodes::LL_ERROR_INVALID_INPUT);
            OnCompletedRequest.ExecuteIfBound(ErrorResponse);
            return "";
        }

        return ULootLockerServerNotificationsRequest::SendNotificationToPlayerWithJsonContent(NotificationType, Priority, RecipientPlayerUlid, MakeShared<FJsonValueObject>(JsonObject), Properties, OnCompletedRequest);
    }


    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayerWithBoolArrayContent(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, const TArray<bool>& Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayerWithIntArrayContent(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, const TArray<int>& Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayerWithLargeIntArrayContent(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, const TArray<long long>& Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, const TArray<double>& Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, const TArray<float>& Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, const TArray<FString>& Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, const TArray<TSharedPtr<FJsonValue>>& Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest);

    /*
    Send a custom notification using the notification system to the specified player.

    @param NotificationType The "type" of this notification. Use this to identify your notifications and segment them from each other. You can set this to any value as long as it follows pattern ^[-_a-z0-9]+\\.[-_a-z0-9]+\\.[-_a-z0-9]+$.
    @param Priority What priority to set for this notification
    @param RecipientPlayerUlid The ulid of the player that should receive this notification
    @param Content The content to send along with this notification
    @param Properties An array of key value pairs to send with this notification. The player can read these key value pairs in the context dictionary.
    @param OnComplete delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    template<typename T>
    static FString SendNotificationToPlayer(const FString& NotificationType, ELootLockerServerNotificationPriority Priority, const FString& RecipientPlayerUlid, const TArray<T>& Content, const TArray<FLootLockerServerNotificationProperty>& Properties, const FLootLockerServerSendNotificationsResponseDelegate& OnCompletedRequest)
    {
        TArray<TSharedPtr<FJsonValue>> JsonArray;
        int i = 0;
        for (const T& cont : Content)
        {
            TSharedPtr<FJsonObject> JsonObject = FJsonObjectConverter::UStructToJsonObject(cont);
            if (!JsonObject.IsValid())
            {
                FLootLockerServerSendNotificationsResponse ErrorResponse = LootLockerServerResponseFactory::Error<FLootLockerServerSendNotificationsResponse>("Object at position " + FString::FromInt(i) + " could not be serialized", LootLockerServerStaticRequestErrorStatusCodes::LL_ERROR_INVALID_INPUT);
                OnCompletedRequest.ExecuteIfBound(ErrorResponse);
                return "";
            }
            ++i;
            JsonArray.Add(MakeShared<FJsonValueObject>(JsonObject));
        }

        return ULootLockerServerNotificationsRequest::SendNotificationToPlayerWithJsonArrayContent(NotificationType, Priority, RecipientPlayerUlid, JsonArray, Properties, OnCompletedRequest);
    }

    /// @}

    //==================================================
    // Referrals
    //==================================================
    /// @addtogroup Referrals
    /// @{

    /*
    Report that a player met the qualifying action of their game_asserted referral program(s). The
    referral is rewarded when this succeeds, so only call it once the game has authoritatively observed
    the qualifying action.
    Requires an authenticated server session: call StartSession first, otherwise the request is
    rejected with a 401 because no x-auth-token is available.

    @param PlayerULID The ULID of the player to assert
    @param OnCompletedRequest Delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    static FString AssertPlayerReferralQualification(const FString& PlayerULID, const FLootLockerServerAssertReferralResponseDelegate& OnCompletedRequest);

    /// @}
};
