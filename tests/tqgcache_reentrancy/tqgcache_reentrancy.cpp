/*
 *  Copyright (c) 2026 Trinity Desktop Project
 *
 *  This file is released under the GNU General Public License version 2.
 */

#include <tqintcache.h>
#include <tqasciicache.h>
#include <tqcache.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>

class CacheValue;
typedef TQIntCache<CacheValue> Cache;

enum CallbackAction {
    NoAction,
    FindOther,
    ClearAgain,
    RemoveOther,
    TakeOther,
    InsertOther,
    InsertOtherThenClear,
    InsertAgain
};

static int destroyedValues = 0;
static bool callbackResult = false;

class CacheValue
{
public:
    CacheValue(Cache *owner, long value, CallbackAction callback = NoAction,
               long argument = 0)
        : cache(owner), id(value), action(callback), argument(argument) {}

    ~CacheValue()
    {
        ++destroyedValues;
        const CallbackAction currentAction = action;
        action = NoAction;
        switch (currentAction) {
        case FindOther: {
            CacheValue *found = cache->find(argument, true);
            callbackResult = found && found->id == argument;
            break;
        }
        case ClearAgain:
            cache->clear();
            callbackResult = cache->totalCost() == (int)cache->count();
            break;
        case RemoveOther:
            callbackResult = cache->remove(argument);
            break;
        case TakeOther: {
            CacheValue *taken = cache->take(argument);
            callbackResult = taken && taken->id == argument;
            delete taken;
            break;
        }
        case InsertOther: {
            CacheValue *inserted = new CacheValue(cache, argument);
            callbackResult = cache->insert(argument, inserted, 1);
            if (!callbackResult) {
                delete inserted;
            }
            break;
        }
        case InsertOtherThenClear: {
            CacheValue *inserted = new CacheValue(cache, argument);
            callbackResult = cache->insert(argument, inserted, 1);
            if (!callbackResult) {
                delete inserted;
            } else {
                cache->clear();
                callbackResult = cache->find(argument, false) == inserted;
            }
            break;
        }
        case InsertAgain: {
            CacheValue *inserted = new CacheValue(cache, argument,
                                                  InsertAgain, argument + 1);
            callbackResult = cache->insert(argument, inserted, 1);
            if (!callbackResult) {
                inserted->action = NoAction;
                delete inserted;
            }
            break;
        }
        case NoAction:
            break;
        }
    }

    Cache *cache;
    long id;
    CallbackAction action;
    long argument;
};

static bool check(bool value, const char *message)
{
    if (!value) {
        std::fprintf(stderr, "FAIL: %s\n", message);
    }
    return value;
}

static CacheValue *makeValue(Cache &cache, long id,
                             CallbackAction action = NoAction,
                             long argument = 0)
{
    return new CacheValue(&cache, id, action, argument);
}

static bool testEvictionReentrantClear()
{
    destroyedValues = 0;
    callbackResult = false;
    Cache cache(2, 17);
    cache.setAutoDelete(true);
    cache.insert(1, makeValue(cache, 1, ClearAgain), 1);
    cache.insert(2, makeValue(cache, 2), 1);
    const bool inserted = cache.insert(3, makeValue(cache, 3), 1);
    return check(inserted, "outer insertion after eviction should succeed") &&
           check(callbackResult, "recursive clear should observe a consistent cache") &&
           check(cache.count() == 1 && cache.totalCost() == 1,
                 "eviction plus recursive clear should keep cost and count aligned") &&
           check(cache.find(3, false) && !cache.find(1, false) &&
                 !cache.find(2, false), "eviction/clear keys should match") &&
           check(destroyedValues == 2, "evicted and recursively cleared values deleted once");
}

static bool testClearRecursiveClear()
{
    destroyedValues = 0;
    callbackResult = false;
    Cache cache(4, 17);
    cache.setAutoDelete(true);
    cache.insert(1, makeValue(cache, 1, ClearAgain), 1);
    cache.insert(2, makeValue(cache, 2), 1);
    cache.insert(3, makeValue(cache, 3), 1);
    cache.clear();
    return check(callbackResult, "recursive clear should see consistent cache state") &&
           check(cache.count() == 0 && cache.totalCost() == 0,
                 "clear should remove its initial entries") &&
           check(destroyedValues == 3, "clear must destroy each entry exactly once");
}

static bool testEvictionReentrantInsert()
{
    destroyedValues = 0;
    callbackResult = false;
    Cache cache(2, 17);
    cache.setAutoDelete(true);
    cache.insert(1, makeValue(cache, 1, InsertOther, 3), 1);
    cache.insert(2, makeValue(cache, 2), 1);
    const bool inserted = cache.insert(4, makeValue(cache, 4), 1);
    return check(inserted && callbackResult, "reentrant insertion should complete") &&
           check(cache.count() == 2 && cache.totalCost() == 2,
                 "outer insertion must re-evaluate capacity after callback insertion") &&
           check(cache.find(3, false) && cache.find(4, false) &&
                 !cache.find(1, false) && !cache.find(2, false),
                 "reentrant and outer insertions should leave the expected keys");
}

static bool testEvictionRepeatedReentrantInsert()
{
    destroyedValues = 0;
    callbackResult = false;
    Cache cache(2, 17);
    cache.setAutoDelete(true);
    cache.insert(1, makeValue(cache, 1, InsertAgain, 10), 1);
    cache.insert(2, makeValue(cache, 2), 1);
    const bool inserted = cache.insert(3, makeValue(cache, 3), 1);
    return check(inserted,
                 "eviction should finish after examining the entries present at entry") &&
           check(callbackResult,
                 "the first callback insertion should succeed within the cost limit") &&
           check(cache.count() == 2 && cache.totalCost() == 2 &&
                 cache.find(3, false) && cache.find(10, false) &&
                 !cache.find(1, false) && !cache.find(2, false),
                 "new callback entries must remain valid and not corrupt LRU accounting");
}

static bool testEvictionReinsertRejectsOuterItem()
{
    destroyedValues = 0;
    callbackResult = false;
    Cache cache(1, 17);
    cache.setAutoDelete(true);
    cache.insert(1, makeValue(cache, 1, InsertAgain, 10), 1);
    CacheValue *rejected = makeValue(cache, 2);
    const bool inserted = cache.insert(2, rejected, 1);
    if (!inserted)
        delete rejected;
    CacheValue *retained = cache.find(10, false);
    const bool stateIsConsistent = !inserted && callbackResult &&
        cache.count() == 1 && cache.totalCost() == 1 && retained &&
        retained->id == 10 && destroyedValues == 2;
    if (retained)
        retained->action = NoAction;
    cache.clear();
    return check(stateIsConsistent,
                 "failed eviction must preserve callback data and caller ownership") &&
           check(cache.count() == 0 && cache.totalCost() == 0 &&
                 destroyedValues == 3,
                 "retained callback data should be removable exactly once");
}

static bool testEvictionReentrantFindPromotion()
{
    destroyedValues = 0;
    callbackResult = false;
    Cache cache(3, 17);
    cache.setAutoDelete(true);
    cache.insert(1, makeValue(cache, 1, FindOther, 2), 1);
    cache.insert(2, makeValue(cache, 2), 1);
    cache.insert(3, makeValue(cache, 3), 1);
    if (!check(cache.insert(4, makeValue(cache, 4), 1) && callbackResult,
               "eviction destructor should be able to promote another LRU entry"))
        return false;
    if (!check(cache.insert(5, makeValue(cache, 5), 1),
               "second insertion should evict according to the promoted LRU order"))
        return false;
    return check(cache.count() == 3 && cache.totalCost() == 3 &&
                 cache.find(2, false) && !cache.find(3, false) &&
                 cache.find(4, false) && cache.find(5, false),
                 "recursive find promotion should preserve the LRU order") &&
           check(destroyedValues == 2,
                 "each evicted value should be destroyed once after promotion");
}

static bool testReentrantDuplicateKey()
{
    destroyedValues = 0;
    callbackResult = false;
    Cache cache(2, 17);
    cache.setAutoDelete(true);
    cache.insert(1, makeValue(cache, 1, InsertOther, 2), 1);
    cache.insert(2, makeValue(cache, 20), 1);
    const bool inserted = cache.insert(2, makeValue(cache, 21), 1);
    if (!check(inserted && callbackResult,
               "duplicate-key insertion should complete after reentrant insert"))
        return false;
    CacheValue *outer = cache.find(2, false);
    if (!check(cache.count() == 2 && cache.totalCost() == 2 && outer &&
               outer->id == 21,
               "both same-key entries should remain indexed with matching LRU nodes"))
        return false;
    CacheValue *taken = cache.take(2);
    const bool firstWasOuterInsert = taken && taken->id == 21;
    delete taken;
    const CacheValue *remaining = cache.find(2, false);
    const bool remainingWasCallbackInsert = remaining && remaining->id == 2;
    const bool removed = cache.remove(2);
    return check(firstWasOuterInsert && remainingWasCallbackInsert && removed,
                 "same-key take/remove should address the matching dictionary entry") &&
           check(cache.count() == 0 && cache.totalCost() == 0,
                 "same-key removals should leave no orphan LRU or dictionary nodes") &&
           check(destroyedValues == 4,
                 "duplicate-key eviction and removals should destroy each value once");
}

static bool testClearReentrantInsert()
{
    destroyedValues = 0;
    callbackResult = false;
    Cache cache(3, 17);
    cache.setAutoDelete(true);
    cache.insert(1, makeValue(cache, 1, InsertOtherThenClear, 9), 1);
    cache.insert(2, makeValue(cache, 2), 1);
    cache.clear();
    const bool retained = cache.count() == 1 && cache.totalCost() == 1 &&
                          cache.find(9, false);
    cache.clear();
    return check(callbackResult, "nested clear should not recurse into new insertions") &&
           check(retained,
                 "clear should retain entries inserted by destructor callbacks") &&
           check(cache.count() == 0 && cache.totalCost() == 0 &&
                 destroyedValues == 3,
                 "retained callback insertion should be removable exactly once");
}

static bool testClearRepeatedReentrantInsert()
{
    destroyedValues = 0;
    callbackResult = false;
    Cache cache(3, 17);
    cache.setAutoDelete(true);
    cache.insert(1, makeValue(cache, 1, InsertAgain, 10), 1);
    cache.clear();
    CacheValue *retained = cache.find(10, false);
    const bool bounded = callbackResult && cache.count() == 1 &&
                         cache.totalCost() == 1 && retained &&
                         retained->id == 10;
    if (retained)
        retained->action = NoAction;
    cache.clear();
    return check(bounded,
                 "clear should retain a reinserted entry without chasing it") &&
           check(cache.count() == 0 && cache.totalCost() == 0 &&
                 destroyedValues == 2,
                 "the retained entry should remain removable exactly once");
}

static bool testDestructorRejectsReentrantInsert()
{
    destroyedValues = 0;
    callbackResult = true;
    {
        Cache cache(3, 17);
        cache.setAutoDelete(true);
        cache.insert(1, makeValue(cache, 1, InsertAgain, 2), 1);
    }
    return check(!callbackResult,
                 "cache destruction should reject insertions from item destructors") &&
           check(destroyedValues == 2,
                 "cache destruction should reject and dispose of reentrant data");
}

static bool testEvictionRecursiveOperations()
{
    bool result = true;
    for (int action = FindOther; action <= TakeOther; ++action) {
        destroyedValues = 0;
        callbackResult = false;
        Cache cache(2, 17);
        cache.setAutoDelete(true);
        cache.insert(1, makeValue(cache, 1, (CallbackAction)action, 2), 1);
        cache.insert(2, makeValue(cache, 2), 1);
        result = check(cache.insert(3, makeValue(cache, 3), 1),
                       "eviction should succeed after a recursive cache operation") && result;
        result = check(callbackResult, "recursive find/remove/take should see valid entries") && result;
        result = check(cache.totalCost() == (int)cache.count(),
                       "recursive remove/take should preserve the cache cost") && result;
    }
    return result;
}

static bool testRejectedInsertOwnership()
{
    destroyedValues = 0;
    Cache cache(1, 17);
    cache.setAutoDelete(true);
    cache.insert(1, makeValue(cache, 1), 1, 10);
    CacheValue *rejected = makeValue(cache, 2);
    const bool inserted = cache.insert(2, rejected, 1, 0);
    if (inserted) {
        return check(false, "lower-priority insert should be rejected") && false;
    }
    delete rejected;
    return check(cache.count() == 1 && cache.totalCost() == 1,
                 "rejected insertion must leave cache accounting unchanged") &&
           check(destroyedValues == 1, "caller must delete rejected data exactly once");
}

static bool testNormalOperations()
{
    destroyedValues = 0;
    Cache cache(31, 17);
    cache.setAutoDelete(true);
    unsigned int state = 0x5a17c9e3U;
    bool ok = true;
    for (int i = 0; i < 20000; ++i) {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        const long key = (state >> 8) % 64;
        switch (state % 7) {
        case 0:
        case 1: {
            CacheValue *value = makeValue(cache, key);
            if (!cache.insert(key, value, 1 + (state % 4), state % 3)) {
                delete value;
            }
            break;
        }
        case 2:
            cache.remove(key);
            break;
        case 3: {
            CacheValue *value = cache.take(key);
            delete value;
            break;
        }
        case 4:
            cache.find(key, false);
            break;
        case 5:
            cache.find(key, true);
            break;
        case 6:
            cache.setMaxCost(1 + (state % 31));
            break;
        }
        ok = check(cache.totalCost() >= 0 && cache.totalCost() <= cache.maxCost(),
                   "ordinary operations should preserve bounded total cost") && ok;
    }
    cache.clear();
    return check(cache.count() == 0 && cache.totalCost() == 0,
                 "ordinary clear should empty the cache") && ok;
}

static bool testSetMaxCost()
{
    destroyedValues = 0;
    Cache cache(4, 17);
    cache.setAutoDelete(true);
    cache.insert(1, makeValue(cache, 1), 1);
    cache.insert(2, makeValue(cache, 2), 1);
    cache.insert(3, makeValue(cache, 3), 1);
    cache.setMaxCost(1);
    return check(cache.maxCost() == 1 && cache.totalCost() == 1 &&
                 cache.count() == 1,
                 "setMaxCost must evict to its requested target") &&
           check(cache.find(3, false) && !cache.find(1, false) &&
                 !cache.find(2, false),
                 "setMaxCost should retain the most recently used item") &&
           check(destroyedValues == 2,
                 "setMaxCost should destroy each evicted value exactly once");
}

static bool testStringAndAsciiCaches()
{
    destroyedValues = 0;
    TQCache<CacheValue> stringCache(2, 17);
    stringCache.setAutoDelete(true);
    stringCache.insert(TQString::fromLatin1("one"), new CacheValue(nullptr, 1), 1);
    stringCache.insert(TQString::fromLatin1("two"), new CacheValue(nullptr, 2), 1);
    if (!check(stringCache.insert(TQString::fromLatin1("three"),
                                  new CacheValue(nullptr, 3), 1),
               "string-key insertion should evict an LRU entry") ||
        !check(stringCache.count() == 2 && stringCache.totalCost() == 2 &&
               !stringCache.find(TQString::fromLatin1("one"), false) &&
               stringCache.find(TQString::fromLatin1("two"), false) &&
               stringCache.find(TQString::fromLatin1("three"), false),
               "string-key dictionary and LRU should remain aligned"))
        return false;
    stringCache.clear();

    TQAsciiCache<CacheValue> asciiCache(2, 17, true, true);
    asciiCache.setAutoDelete(true);
    char firstKey[] = "first";
    asciiCache.insert(firstKey, new CacheValue(nullptr, 4), 1);
    firstKey[0] = 'X';
    asciiCache.insert("second", new CacheValue(nullptr, 5), 1);
    if (!check(asciiCache.find("first", false) && !asciiCache.find("Xirst", false),
               "ASCII cache should own a copy of inserted keys") ||
        !check(asciiCache.insert("third", new CacheValue(nullptr, 6), 1),
               "ASCII-key insertion should evict an LRU entry") ||
        !check(asciiCache.count() == 2 && asciiCache.totalCost() == 2 &&
               !asciiCache.find("first", false) &&
               asciiCache.find("second", false) &&
               asciiCache.find("third", false),
               "ASCII-key dictionary and LRU should remain aligned"))
        return false;
    asciiCache.clear();
    return check(destroyedValues == 6,
                 "string and ASCII cache eviction/clear should destroy each value once");
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        std::fprintf(stderr, "usage: tqgcache_reentrancy CASE\n");
        return 2;
    }
    bool ok = false;
    if (!std::strcmp(argv[1], "normal-operations")) ok = testNormalOperations();
    else if (!std::strcmp(argv[1], "set-max-cost")) ok = testSetMaxCost();
    else if (!std::strcmp(argv[1], "rejected-insert")) ok = testRejectedInsertOwnership();
    else if (!std::strcmp(argv[1], "eviction-clear")) ok = testEvictionReentrantClear();
    else if (!std::strcmp(argv[1], "clear-recursive")) ok = testClearRecursiveClear();
    else if (!std::strcmp(argv[1], "eviction-insert")) ok = testEvictionReentrantInsert();
    else if (!std::strcmp(argv[1], "eviction-insert-repeat")) ok = testEvictionRepeatedReentrantInsert();
    else if (!std::strcmp(argv[1], "eviction-reinsert-reject")) ok = testEvictionReinsertRejectsOuterItem();
    else if (!std::strcmp(argv[1], "eviction-find-promotion")) ok = testEvictionReentrantFindPromotion();
    else if (!std::strcmp(argv[1], "reentrant-duplicate-key")) ok = testReentrantDuplicateKey();
    else if (!std::strcmp(argv[1], "clear-insert")) ok = testClearReentrantInsert();
    else if (!std::strcmp(argv[1], "clear-insert-repeat")) ok = testClearRepeatedReentrantInsert();
    else if (!std::strcmp(argv[1], "destructor-insert")) ok = testDestructorRejectsReentrantInsert();
    else if (!std::strcmp(argv[1], "recursive-operations")) ok = testEvictionRecursiveOperations();
    else if (!std::strcmp(argv[1], "string-ascii")) ok = testStringAndAsciiCaches();
    else {
        std::fprintf(stderr, "unknown test case: %s\n", argv[1]);
        return 2;
    }
    return ok ? 0 : 1;
}
