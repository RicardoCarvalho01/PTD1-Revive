#include "configuration.hpp"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>


namespace
{
    using Arguments = std::vector<std::string_view>;
    using Environment = std::unordered_map<std::string, std::string>;


    TEST(ConfigurationTest, UsesDefaultsWhenNothingIsConfigured)
    {
        Configuration const configuration = parse_configuration({});

        EXPECT_EQ(configuration.port, 8080);
        EXPECT_EQ(configuration.database_path, "data/ptd1.db");
        EXPECT_FALSE(configuration.show_help);
    }


    TEST(ConfigurationTest, ParsesPortAndDatabasePathArguments)
    {
        Configuration const configuration = parse_configuration({
            "--port", "9090",
            "--db-path", "./data/dev.db"
        });

        EXPECT_EQ(configuration.port, 9090);
        EXPECT_EQ(configuration.database_path, "./data/dev.db");
    }


    TEST(ConfigurationTest, ReadsEnvironmentDefaults)
    {
        Environment const environment{
            {"PTD1_PORT", "9091"},
            {"PTD1_DB_PATH", "/tmp/ptd1-test.db"}
        };

        Configuration const configuration = parse_configuration({}, environment);

        EXPECT_EQ(configuration.port, 9091);
        EXPECT_EQ(configuration.database_path, "/tmp/ptd1-test.db");
    }


    TEST(ConfigurationTest, CommandLineOverridesEnvironment)
    {
        Environment const environment{
            {"PTD1_PORT", "9091"},
            {"PTD1_DB_PATH", "/tmp/environment.db"}
        };

        Configuration const configuration = parse_configuration(
            {"--port", "9092", "--db-path", "./cli.db"},
            environment
        );

        EXPECT_EQ(configuration.port, 9092);
        EXPECT_EQ(configuration.database_path, "./cli.db");
    }


    TEST(ConfigurationTest, AcceptsHelpOptions)
    {
        EXPECT_TRUE(parse_configuration({"--help"}).show_help);
        EXPECT_TRUE(parse_configuration({"-h"}).show_help);
    }


    TEST(ConfigurationTest, RejectsInvalidPorts)
    {
        for ( std::string_view const port : {"0", "65536", "abc", "8080x", "-1", ""} ) {
            EXPECT_THROW(parse_configuration({"--port", port}), std::invalid_argument) << port;
        }
    }


    TEST(ConfigurationTest, RejectsInvalidPortFromEnvironment)
    {
        EXPECT_THROW(
            parse_configuration({}, Environment{{"PTD1_PORT", "not-a-port"}}),
            std::invalid_argument
        );
    }


    TEST(ConfigurationTest, RejectsMissingOptionValues)
    {
        EXPECT_THROW(parse_configuration({"--port"}), std::invalid_argument);
        EXPECT_THROW(parse_configuration({"--db-path"}), std::invalid_argument);
        EXPECT_THROW(parse_configuration({"--port", "--db-path", "db.sqlite"}), std::invalid_argument);
    }


    TEST(ConfigurationTest, RejectsUnknownArguments)
    {
        EXPECT_THROW(parse_configuration({"--host", "localhost"}), std::invalid_argument);
    }


    TEST(ConfigurationTest, RejectsEmptyDatabasePath)
    {
        EXPECT_THROW(parse_configuration({"--db-path", ""}), std::invalid_argument);
    }
}
