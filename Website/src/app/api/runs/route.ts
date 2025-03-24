import { NextResponse } from 'next/server';
import connectDB from '@/lib/mongodb';
import CarData from '@/models/CarData';

export async function GET() {
  try {
    await connectDB();

    // Get unique run IDs and their data
    const runs = await CarData.aggregate([
      {
        $group: {
          _id: '$runId',
          timestamp: { $first: '$timestamp' },
          duration: {
            $sum: {
              $divide: [
                { $subtract: [{ $last: '$timestamp' }, { $first: '$timestamp' }] },
                1000
              ]
            }
          },
          maxSpeed: { $max: '$speed' },
          maxAcceleration: { $max: '$acceleration' }
        }
      },
      {
        $project: {
          _id: 0,
          runId: '$_id',
          timestamp: 1,
          duration: 1,
          maxSpeed: 1,
          maxAcceleration: 1
        }
      },
      {
        $sort: { timestamp: -1 }
      }
    ]);

    return NextResponse.json(runs);
  } catch (error) {
    console.error('Error fetching runs:', error);
    return NextResponse.json(
      { error: 'Failed to fetch runs' },
      { status: 500 }
    );
  }
} 