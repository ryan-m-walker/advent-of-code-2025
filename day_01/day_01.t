#!/usr/bin/env perl
use strict;
use warnings;
use Test::More tests => 4;
use FindBin;

require "$FindBin::Bin/day_01.pl";

sub slurp {
    my ($path) = @_;
    open my $fh, '<', "$FindBin::Bin/$path" or die "could not open $path: $!";
    return do { local $/; <$fh> };
}

my $test_input = slurp('test_input.txt');

my ( $part_1, $part_2 ) = day_1($test_input);
is( $part_1, 3, 'part 1 test input' );
is( $part_2, 6, 'part 2 test input' );

my ( undef, $right ) = day_1('R60');
is( $right, 1, 'part 2 one full rotation right' );

my ( undef, $left ) = day_1('L60');
is( $left, 1, 'part 2 one full rotation left' );
