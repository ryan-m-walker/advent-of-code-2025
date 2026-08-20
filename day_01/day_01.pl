#!/usr/bin/env perl
use strict;
use warnings;

sub parse_input {
    my ($input) = @_;

    my @dirs;

    for my $line ( split /\n/, $input ) {
        $line =~ s/^\s+|\s+$//g;
        next unless length $line;

        my ( $dir, $amount ) = ( substr( $line, 0, 1 ), substr( $line, 1 ) );

        if ( $dir eq 'L' ) {
            push @dirs, -$amount;
        }
        elsif ( $dir eq 'R' ) {
            push @dirs, $amount;
        }
        else {
            die "unexpected dir";
        }
    }

    return @dirs;
}

sub day_1 {
    my ($input) = @_;

    my @dirs = parse_input($input);

    my $zero_count       = 0;
    my $zero_click_count = 0;
    my $current          = 50;

    for my $dir (@dirs) {
        for ( 1 .. abs $dir ) {
            $current += $dir < 0 ? -1 : 1;

            $current = 0  if $current == 100;
            $current = 99 if $current == -1;

            $zero_click_count++ if $current == 0;
        }

        $zero_count++ if $current == 0;
    }

    return ( $zero_count, $zero_click_count );
}

unless (caller) {
    my $path = shift @ARGV // 'input.txt';

    open my $fh, '<', $path or die "could not open $path: $!";
    my $input = do { local $/; <$fh> };
    close $fh;

    my ( $part_1, $part_2 ) = day_1($input);

    print "[part_1] = $part_1\n";
    print "[part_2] = $part_2\n";
}

1;
