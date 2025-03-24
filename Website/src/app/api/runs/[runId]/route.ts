import { NextResponse } from 'next/server';
import connectDB from '@/lib/mongodb';
import CarData from '@/models/CarData';

export async function GET(
  request: Request,
  { params }: { params: { runId: string } }
) {
  try {
    await connectDB();

    const runData = await CarData.find({ runId: params.runId })
      .sort({ timestamp: 1 })
      .select('timestamp speed acceleration rpm temperature latitude longitude');

    return NextResponse.json(runData);
  } catch (error) {
    console.error('Error fetching run data:', error);
    return NextResponse.json(
      { error: 'Failed to fetch run data' },
      { status: 500 }
    );
  }
} 